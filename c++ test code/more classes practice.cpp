#include <iostream> 
#include <string>
#include <vector>

class item {
 public:
 std::string name;
 double weight;

};

class inventory {
    public:
    std::vector<item> items;
    double max_weight;

    void add_item(item newitem) {
    double total_weight = 0;
    
    for (int i = 0; i < items.size(); i++) {
        total_weight = total_weight + items[i].weight;
    } // loop ends here, total is now calculated
    
    if (total_weight + newitem.weight > max_weight) {
        std::cout << "Too heavy!\n";
    }
    else {
        items.push_back(newitem);
    }
 }// end of add_item function

   void remove_item(std::string name) {  // name = "Shield"
    for (int i = 0; i < items.size(); i++) {
        if (items[i].name == name) {  // is this item called "Shield"?
            items.erase(items.begin() + i);
            break;
        }
    }
   } //end of remove_item

    void List_items() {

        for (item i : items)
        {
            std::cout << i.name << " - " << i.weight << "kg\n";
        }
    }

};

int main() {

 item newitem;
 inventory storage;
 storage.max_weight = 10.0;
 std::string command;
 std::string name_choice;

 while (true) {

    std::cout << "Enter a command. (add / remove / list / quit)\n";
    std::cin >> command;

    if (command == "add")
    {
        std::string item_name;
        std::cout << "Enter name: ";
        std::cin >> item_name;
        newitem.name = item_name;

        double weight;
        std::cout << "Enter weight: ";
        std::cin >> weight;
        newitem.weight = weight;

        storage.add_item(newitem);
    }
    else if (command == "remove")
    {
        std::string name_item;
        std::cout << "Enter Item name: ";
        std::cin >> name_item;
        storage.remove_item(name_item);
    }

    else if (command == "list")
    {
         storage.List_items();
    }

    else if (command == "quit")
    {
        break;
    } 

    else{std::cout << "UNKNOWN COMMAND\n";}

 } //end of while statement

 return 0;
} //end of main 
