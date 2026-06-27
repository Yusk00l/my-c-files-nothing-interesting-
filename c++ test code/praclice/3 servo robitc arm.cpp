/**
 * @file    robotic_arm_stm32.cpp
 * @brief   3-Servo Robotic Arm Controller — STM32 HAL (C++17)
 *
 * Hardware assumptions
 * ────────────────────
 *  MCU  : STM32F4xx (any STM32 with 3+ PWM-capable timer channels works)
 *  Timer: TIM3, 50 Hz (20 ms period), APB1 @ 84 MHz
 *           → Prescaler = 83  (84 MHz / 84 = 1 MHz tick)
 *           → ARR       = 19999 (1 MHz / 20 000 = 50 Hz)
 *
 *  Servo assignments
 *  ┌────────────┬────────────┬────────────────────┐
 *  │ Joint      │ Channel    │ GPIO               │
 *  ├────────────┼────────────┼────────────────────┤
 *  │ Base       │ TIM3_CH1   │ PA6  (AF2)         │
 *  │ Shoulder   │ TIM3_CH2   │ PA7  (AF2)         │
 *  │ Elbow      │ TIM3_CH3   │ PB0  (AF2)         │
 *  └────────────┴────────────┴────────────────────┘
 *
 *  Standard SG90 / MG996R servo pulse range:
 *      500 µs  →  0°
 *     2500 µs  → 180°
 *
 * @author  Your Name
 * @date    2026
 */

#include "stm32f4xx_hal.h"
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <array>

/* ═══════════════════════════════════════════════════════════════════════════
 *  S E R V O   C L A S S
 * ═══════════════════════════════════════════════════════════════════════════ */

/**
 * @class Servo
 * @brief Abstracts a single PWM-controlled servo motor.
 *
 * Converts an angle in degrees to a timer compare value and writes it
 * directly to the STM32 capture/compare register via HAL.
 */
class Servo
{
public:
    /* ── Construction ─────────────────────────────────────────────────────── */

    /**
     * @param htim        Pointer to the HAL timer handle.
     * @param channel     Timer channel (TIM_CHANNEL_1 … TIM_CHANNEL_4).
     * @param minPulse_us Pulse width in µs corresponding to 0°   (default 500).
     * @param maxPulse_us Pulse width in µs corresponding to 180° (default 2500).
     */
    Servo(TIM_HandleTypeDef* htim,
          uint32_t           channel,
          uint16_t           minPulse_us = 500u,
          uint16_t           maxPulse_us = 2500u)
        : m_htim        { htim        }
        , m_channel     { channel     }
        , m_minPulse    { minPulse_us }
        , m_maxPulse    { maxPulse_us }
        , m_currentAngle{ 0.0f       }
    {}

    /* ── Lifecycle ────────────────────────────────────────────────────────── */

    /** Start PWM output and move to the home position (0°). */
    HAL_StatusTypeDef init()
    {
        HAL_StatusTypeDef status = HAL_TIM_PWM_Start(m_htim, m_channel);
        if (status == HAL_OK) {
            setAngle(0.0f);
        }
        return status;
    }

    /** Stop PWM output (servo de-energised). */
    void deinit()
    {
        HAL_TIM_PWM_Stop(m_htim, m_channel);
    }

    /* ── Control ──────────────────────────────────────────────────────────── */

    /**
     * @brief  Move the servo to the specified angle.
     * @param  degrees  Target angle [0.0 … 180.0].  Clamped automatically.
     */
    void setAngle(float degrees)
    {
        degrees        = clamp(degrees, 0.0f, 180.0f);
        m_currentAngle = degrees;
        __HAL_TIM_SET_COMPARE(m_htim, m_channel, angleToPulse(degrees));
    }

    /**
     * @brief  Incrementally change the current angle.
     * @param  delta  Degrees to add (negative = reverse direction).
     */
    void adjustAngle(float delta)
    {
        setAngle(m_currentAngle + delta);
    }

    /* ── Query ────────────────────────────────────────────────────────────── */

    [[nodiscard]] float   getAngle()   const { return m_currentAngle; }
    [[nodiscard]] uint32_t getChannel() const { return m_channel;     }

private:
    /* ── Helpers ──────────────────────────────────────────────────────────── */

    /**
     * @brief Map angle [0°–180°] → timer compare value (= pulse width in µs
     *        when the timer tick is 1 MHz).
     */
    [[nodiscard]] uint32_t angleToPulse(float degrees) const
    {
        const float ratio = degrees / 180.0f;
        return static_cast<uint32_t>(
            m_minPulse + ratio * static_cast<float>(m_maxPulse - m_minPulse)
        );
    }

    template<typename T>
    static T clamp(T value, T lo, T hi)
    {
        return value < lo ? lo : (value > hi ? hi : value);
    }

    /* ── Members ──────────────────────────────────────────────────────────── */

    TIM_HandleTypeDef* m_htim;
    uint32_t           m_channel;
    uint16_t           m_minPulse;
    uint16_t           m_maxPulse;
    float              m_currentAngle;
};


/* ═══════════════════════════════════════════════════════════════════════════
 *  R O B O T I C   A R M   C L A S S
 * ═══════════════════════════════════════════════════════════════════════════ */

/**
 * @class RoboticArm
 * @brief Coordinates three servo joints: Base → Shoulder → Elbow.
 *
 * Provides joint-level control and a simple linear interpolation sweep
 * for smooth transitions.
 */
class RoboticArm
{
public:
    /** Strongly-typed joint index — prevents magic numbers at call sites. */
    enum class Joint : uint8_t
    {
        Base     = 0,
        Shoulder = 1,
        Elbow    = 2
    };

    /* ── Construction ─────────────────────────────────────────────────────── */

    RoboticArm(TIM_HandleTypeDef* htim)
        : m_servos
          {
              Servo{ htim, TIM_CHANNEL_1 },   // Base
              Servo{ htim, TIM_CHANNEL_2 },   // Shoulder
              Servo{ htim, TIM_CHANNEL_3 }    // Elbow
          }
    {}

    /* ── Lifecycle ────────────────────────────────────────────────────────── */

    /**
     * @brief  Initialise all three servos and move to the home pose.
     * @return HAL_OK if all servos started successfully.
     */
    HAL_StatusTypeDef init()
    {
        for (auto& servo : m_servos)
        {
            if (servo.init() != HAL_OK) {
                return HAL_ERROR;
            }
        }
        moveToHome();
        return HAL_OK;
    }

    /* ── Pose Control ─────────────────────────────────────────────────────── */

    /**
     * @brief  Set a single joint to a target angle immediately.
     * @param  joint    Which joint to move.
     * @param  degrees  Target angle [0°–180°].
     */
    void setJoint(Joint joint, float degrees)
    {
        m_servos[static_cast<uint8_t>(joint)].setAngle(degrees);
    }

    /**
     * @brief  Move all joints simultaneously to a target pose.
     * @param  base      Base angle in degrees.
     * @param  shoulder  Shoulder angle in degrees.
     * @param  elbow     Elbow angle in degrees.
     */
    void setPose(float base, float shoulder, float elbow)
    {
        m_servos[static_cast<uint8_t>(Joint::Base    )].setAngle(base);
        m_servos[static_cast<uint8_t>(Joint::Shoulder)].setAngle(shoulder);
        m_servos[static_cast<uint8_t>(Joint::Elbow   )].setAngle(elbow);
    }

    /** Move all joints to the neutral home position (90° / 90° / 90°). */
    void moveToHome()
    {
        setPose(90.0f, 90.0f, 90.0f);
    }

    /* ── Smooth Sweep ─────────────────────────────────────────────────────── */

    /**
     * @brief  Linearly interpolate a single joint from its current angle to
     *         a target angle over a given duration.
     *
     * @note   Blocking — uses HAL_Delay internally.
     *         For non-blocking use, migrate this logic to a periodic timer ISR
     *         or an RTOS task.
     *
     * @param  joint        Which joint to sweep.
     * @param  targetAngle  Destination angle in degrees.
     * @param  durationMs   Total travel time in milliseconds.
     * @param  steps        Number of intermediate positions (resolution).
     */
    void sweepJoint(Joint    joint,
                    float    targetAngle,
                    uint32_t durationMs,
                    uint16_t steps = 50u)
    {
        Servo&      servo      = m_servos[static_cast<uint8_t>(joint)];
        const float startAngle = servo.getAngle();
        const float delta      = targetAngle - startAngle;
        const uint32_t delayMs = durationMs / steps;

        for (uint16_t i = 1; i <= steps; ++i)
        {
            const float t = static_cast<float>(i) / static_cast<float>(steps);
            servo.setAngle(startAngle + t * delta);
            HAL_Delay(delayMs);
        }
    }

    /* ── Query ────────────────────────────────────────────────────────────── */

    [[nodiscard]] float getJointAngle(Joint joint) const
    {
        return m_servos[static_cast<uint8_t>(joint)].getAngle();
    }

private:
    std::array<Servo, 3> m_servos;
};


/* ═══════════════════════════════════════════════════════════════════════════
 *  T I M E R   C O N F I G U R A T I O N   H E L P E R
 * ═══════════════════════════════════════════════════════════════════════════ */

/**
 * @brief  Configure TIM3 for 50 Hz PWM on CH1, CH2, and CH3.
 *
 * Call this BEFORE RoboticArm::init().
 * GPIO alternate-function setup (PA6, PA7, PB0 → AF2) is assumed to be
 * handled by CubeMX-generated code in gpio.c / tim.c.
 */
static HAL_StatusTypeDef TIM3_PWM_Config(TIM_HandleTypeDef* htim)
{
    /* ── Base timer ──────────────────────────────────────────────────────── */
    htim->Instance               = TIM3;
    htim->Init.Prescaler         = 83u;      // 84 MHz / 84 = 1 MHz tick
    htim->Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim->Init.Period            = 19999u;   // 1 MHz / 20 000 = 50 Hz
    htim->Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    if (HAL_TIM_PWM_Init(htim) != HAL_OK) {
        return HAL_ERROR;
    }

    /* ── OC channel config (same for all three channels) ─────────────────── */
    TIM_OC_InitTypeDef oc{};
    oc.OCMode     = TIM_OCMODE_PWM1;
    oc.Pulse      = 1500u;                   // 1500 µs → 90° (start centred)
    oc.OCPolarity = TIM_OCPOLARITY_HIGH;
    oc.OCFastMode = TIM_OCFAST_DISABLE;

    for (uint32_t ch : { TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3 })
    {
        if (HAL_TIM_PWM_ConfigChannel(htim, &oc, ch) != HAL_OK) {
            return HAL_ERROR;
        }
    }

    return HAL_OK;
}


/* ═══════════════════════════════════════════════════════════════════════════
 *  E N T R Y   P O I N T
 * ═══════════════════════════════════════════════════════════════════════════ */

int main()
{
    /* ── HAL & clock init (generated by CubeMX) ──────────────────────────── */
    HAL_Init();
    SystemClock_Config();   // 84 MHz HSE + PLL

    /* ── Configure TIM3 for servo PWM ───────────────────────────────────── */
    TIM_HandleTypeDef htim3{};
    if (TIM3_PWM_Config(&htim3) != HAL_OK)
    {
        Error_Handler();
    }

    /* ── Instantiate and initialise the robotic arm ─────────────────────── */
    RoboticArm arm(&htim3);
    if (arm.init() != HAL_OK)
    {
        Error_Handler();
    }

    /* ── Demo sequence ───────────────────────────────────────────────────── */
    HAL_Delay(1000u);   // Allow servos to reach home before moving

    // 1. Rotate base left, then right
    arm.sweepJoint(RoboticArm::Joint::Base, 30.0f,  800u);
    arm.sweepJoint(RoboticArm::Joint::Base, 150.0f, 800u);
    arm.sweepJoint(RoboticArm::Joint::Base, 90.0f,  600u);
    HAL_Delay(500u);

    // 2. Raise shoulder
    arm.sweepJoint(RoboticArm::Joint::Shoulder, 45.0f, 700u);
    HAL_Delay(300u);

    // 3. Extend elbow
    arm.sweepJoint(RoboticArm::Joint::Elbow, 135.0f, 700u);
    HAL_Delay(500u);

    // 4. Return to home
    arm.moveToHome();
    HAL_Delay(1000u);

    /* ── Main loop ───────────────────────────────────────────────────────── */
    while (true)
    {
        /*
         *  In a real application this loop would:
         *    • Read UART / CAN commands and map them to arm.setJoint() calls
         *    • Run a PID controller with encoder feedback
         *    • Execute a pre-programmed sequence stored in flash
         */
        HAL_Delay(10u);
    }
}