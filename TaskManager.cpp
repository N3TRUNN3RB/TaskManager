#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#define NOMINMAX
#include <windows.h>

struct Task // groups a description with a completion flag
{
    std::string description;
    bool complete = false;
};

void setTextColor(WORD color) // color
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        color
    );
}

int main()
{
    setTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY); // SETS COLOR
    // This tells us where the file is located
    std::cout << "Data folder: "
        << std::filesystem::current_path() << "\n\n";

    int choice = 0;
    std::vector<Task> tasks; // stores all tasks

    std::ifstream inputFile("tasks.txt");
    int savedStatus;
    std::string savedDescription;

    while (inputFile >> savedStatus)
    {
        inputFile.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (std::getline(inputFile, savedDescription))
        {
            Task savedTask;
            savedTask.description = savedDescription;
            savedTask.complete = (savedStatus == 1);
            tasks.push_back(savedTask);
        }
    }

    
    //std::cout << "|============|\n";
    //std::cout << "|TASK MANAGER|\n";
    //std::cout << "|============|\n";
   
    

    //std::cout << "STATUS:\nREADY...\n";

    while (choice != 5)
    {

        std::cout << R"(
              /\_/\  
             ( o.o ) 
              > ^ <  
       .------------------.
      /    TASK MANAGER    \
     |     STATUS: READY    |
     |   PERSONAL USE ONLY  |
      \____________________/
           ||        ||
           ||        ||
___________||________||___________
)";

        std::cout << "\n1 > VIEW TASKS\n";
        std::cout << "2 > ADD TASKS\n";
        std::cout << "3 > COMPLETE TASKS\n";
        std::cout << "4 > DELETE TASKS\n";
        std::cout << "5 > EXIT PROGRAM\n";
        std::cout << "\nSELECT OPTION: ";

        std::cin >> choice;

        switch (choice)
        {
        case 1:
            if (tasks.empty())
            {
                std::cout << "\nEMPTY...\n";
            }
            else
            {
                std::cout << "\n--- TASKS ---\n";

                for (std::size_t i = 0; i < tasks.size(); ++i)
                {
                    std::string status = tasks[i].complete
                        ? "COMPLETE"
                        : "PENDING";

                    std::cout << i + 1 << ". [" << status << "] "
                        << tasks[i].description << "\n";
                }
            }
            break;

        case 2:
        {
            Task newTask;

            // Discard the leftover newline before reading the full task name.
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "\nENTER DESCRIPTION: ";
            std::getline(std::cin, newTask.description);

            tasks.push_back(newTask); // adds a new task
            std::cout << "\nTASK ADDED...\n";
            break;
        }

        case 3:
            if (tasks.empty())
            {
                std::cout << "\nEMPTY";
            }
            else
            {
                std::size_t taskNumber;

                std::cout << "\nENTER TASK ID: ";

                if (std::cin >> taskNumber &&
                    taskNumber >= 1 &&
                    taskNumber <= tasks.size())
                {
                    tasks[taskNumber - 1].complete = true;
                    std::cout << "\nCOMPLETED...\n";
                }
                else
                {
                    std::cout << "\nINVALID...\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
            break;

        case 4:
            if (tasks.empty())
            {
                std::cout << "\nEMPTY...\n";
            }
            else
            {
                std::cout << "\n--- TASKS ---\n";

                for (std::size_t i = 0; i < tasks.size(); ++i)
                {
                    std::cout << i + 1 << ". "
                        << tasks[i].description << "\n";
                }

                std::size_t taskNumber;
                std::cout << "\nENTER TASK ID: ";

                if (std::cin >> taskNumber &&
                    taskNumber >= 1 &&
                    taskNumber <= tasks.size())
                {
                    tasks.erase(tasks.begin() + (taskNumber - 1));
                    std::cout << "\nDELETED...\n";
                }
                else
                {
                    std::cout << "\nINVALID...\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
            break;

        case 5:
        {
            std::ofstream outputFile("tasks.txt");

            if (outputFile)
            {
                for (const Task& task : tasks)
                {
                    outputFile << (task.complete ? 1 : 0) << '\n';
                    outputFile << task.description << '\n';
                }

std::cout << R"(
 /\_/\  
( X.X ) 
 > ^ <  
)";
                std::cout << "\nSAVED...CLOSING...\n";
            }
            else
            {
                std::cout << "\nERROR: Could not save tasks.\n";
            }

            break;
        }

        default:
            std::cout << "\nINVALID...\n";
        }
    }

    return 0;
}