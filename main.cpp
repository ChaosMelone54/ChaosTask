#include <iostream>
#include <chrono>
#include <ctime>
#include <thread>
#include <string>
#include <iomanip>
#include <list>

class ToDoItem {
private:
    uint64_t id;
    std::string description;
    std::string time_task_was_added;
    bool completed;

public:
    ToDoItem() : id(0), description(""), time_task_was_added(""), completed(false) {};
    ~ToDoItem() = default;

    bool create(std::string new_description, uint64_t NextAvaiableId, std::string current_time) {
        id = NextAvaiableId;
        description = new_description;
        time_task_was_added = current_time;
        return true;
    }

    int getId() { return id; };
    std::string getDescription() { return description; };
    std::string getTimeTaskWasAdded() { return time_task_was_added; };
    bool IsCompleted() { return completed; };
};

uint64_t getNextAviableId (std::list<ToDoItem>todoitems) {
    uint64_t lastId = 0;

    //checks if list is empty and returns 0
    if(todoitems.empty())
        return 0;

    //gets last item and returns it's id
    ToDoItem lastitem = todoitems.back();
    lastId = lastitem.getId();
    lastId++;

    return lastId;
}

//Gets current localtime
std::string get_current_time() {

    //Gets current time from system clock
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    //Creates new stringstream and converts time in dd-mm-yy format
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%d.%m.%Y | %X");

    //returns a string object
    return ss.str();
}

void timer(int seconds) {
    std::cout << "Time Remaining: " << seconds << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
}

int main() {
    std::string version = "v0.0.1";
    std::list<ToDoItem> todoitems;
    std::list<ToDoItem>::iterator it;

    todoitems.clear();

    ToDoItem test;
    test.create("this is a test", getNextAviableId(todoitems), get_current_time());
    todoitems.push_back(test);


    while(1) {
        //system("clear");
        std::cout << "ChaosTask - " << version << std::endl;
        std::cout << std::endl << std::endl;

        for(it = todoitems.begin(); it != todoitems.end(); it++) {
            std::cout <<std::endl << it->getId() << " | " << it->getDescription() << " | " << it->getTimeTaskWasAdded() << " | " << it->IsCompleted();
            std::cout << std::endl << getNextAviableId(todoitems) << std::endl;
        }

        break;
    }

    return 0;
}
