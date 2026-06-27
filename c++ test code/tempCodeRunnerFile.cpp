
        ;
    }

    auto end = std::chrono::steady_clock::now();

    auto elapsed = end - start;

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();

    std::cout << "It took " << ms << " Milliseconds for this loop to complete" << std::endl;
    std::cout << "OR in seconds it took: " << seconds << " Seconds" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(10)); //pauses for 10 seconds

    //-------------
    std::cout << "\n\nWORKING\n\n";



    return 0;
}