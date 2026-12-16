#define NOMINMAX
#include <windows.h>

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

enum class Priority
{
    Low = 1,
    Normal = 2,
    High = 3
};

struct Task
{
    std::string description;
    bool complete = false;
    Priority priority = Priority::Normal;
};

void setTextColor(WORD color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        color
    );
}

std::string priorityName(Priority priority)
{
    setTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY); // SETS COLOR
    // This tells us where the file is located
    std::cout << "Data folder: "
        << std::filesystem::current_path() << "\n\n";

std::vector<Task> loadTasks(const std::string& fileName)
{
    std::vector<Task> tasks;
    std::ifstream inputFile(fileName);

    std::string firstLine;

    if (!std::getline(inputFile, firstLine))
    {
        return tasks;
    }

    if (firstLine == "TASKMANAGER_V2")
    {
        int savedStatus;
        int savedPriority;
        std::string savedDescription;

        while (inputFile >> savedStatus)
        {
            inputFile.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            if (!(inputFile >> savedPriority))
            {
                break;
            }

            inputFile.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            if (!std::getline(inputFile, savedDescription))
            {
                break;
            }

            if ((savedStatus == 0 || savedStatus == 1) &&
                savedPriority >= 1 && savedPriority <= 3)
            {
                Task task;
                task.description = savedDescription;
                task.complete = (savedStatus == 1);
                task.priority = static_cast<Priority>(savedPriority);
                tasks.push_back(task);
            }
        }
    }
    else
    {
        // Load the older format. These tasks receive Normal priority.
        std::istringstream statusLine(firstLine);
        int savedStatus;
        std::string savedDescription;

        if (!(statusLine >> savedStatus) ||
            (savedStatus != 0 && savedStatus != 1))
        {
            return tasks;
        }

        if (std::getline(inputFile, savedDescription))
        {
            Task task;
            task.description = savedDescription;
            task.complete = (savedStatus == 1);
            tasks.push_back(task);
        }

        while (inputFile >> savedStatus)
        {
            inputFile.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            if (savedStatus != 0 && savedStatus != 1)
            {
                break;
            }

            if (!std::getline(inputFile, savedDescription))
            {
                break;
            }

            Task task;
            task.description = savedDescription;
            task.complete = (savedStatus == 1);
            tasks.push_back(task);
        }
    }

    return tasks;
}

bool saveTasks(const std::vector<Task>& tasks, const std::string& fileName)
{
    std::ofstream outputFile(fileName);

    if (!outputFile)
    {
        std::cerr << "\nERROR: Could not open the task file for saving.\n";
        return false;
    }

    outputFile << "TASKMANAGER_V2\n";

    for (const Task& task : tasks)
    {
        outputFile << (task.complete ? 1 : 0) << '\n';
        outputFile << static_cast<int>(task.priority) << '\n';
        outputFile << task.description << '\n';
    }

    if (!outputFile)
    {
        std::cerr << "\nERROR: Could not finish saving the task file.\n";
        return false;
    }

    return true;
}

void showTasks(const std::vector<Task>& tasks)
{
    if (tasks.empty())
    {
        std::cout << "\nEMPTY...\n";
        return;
    }

    std::cout << "\n--- TASKS ---\n";

    for (std::size_t i = 0; i < tasks.size(); ++i)
    {
        const std::string status = tasks[i].complete
            ? "COMPLETE"
            : "PENDING";

        std::cout << i + 1 << ". [" << status << "] ["
            << priorityName(tasks[i].priority) << "] "
            << tasks[i].description << '\n';
    }
}

int readMenuChoice()
{
    int choice;

    if (!(std::cin >> choice))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');
        return 0;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');

    return choice;
}

bool readTaskNumber(std::size_t taskCount, std::size_t& taskNumber)
{
    std::cout << "\nENTER TASK ID: ";

    if (!(std::cin >> taskNumber))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "\nINVALID TASK ID...\n";
        return false;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');

    if (taskNumber < 1 || taskNumber > taskCount)
    {
        std::cout << "\nINVALID TASK ID...\n";
        return false;
    }

    return true;
}

Priority readPriority()
{
    int choice;

    while (true)
    {
        std::cout << "\nSELECT PRIORITY:\n";
        std::cout << "1 > LOW\n";
        std::cout << "2 > NORMAL\n";
        std::cout << "3 > HIGH\n";
        std::cout << "ENTER PRIORITY: ";

        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "\nINVALID PRIORITY...\n";
            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice >= 1 && choice <= 3)
        {
            return static_cast<Priority>(choice);
        }

        std::cout << "\nENTER 1, 2, OR 3...\n";
    }
}

void addTask(std::vector<Task>& tasks, const std::string& fileName)
{
    Task newTask;

    std::cout << "\nENTER DESCRIPTION: ";
    std::getline(std::cin, newTask.description);

    if (newTask.description.empty())
    {
        std::cout << "\nTASK DESCRIPTION CANNOT BE EMPTY...\n";
        return;
    }

    newTask.priority = readPriority();
    tasks.push_back(newTask);

    if (saveTasks(tasks, fileName))
    {
        std::cout << "\nTASK ADDED AND SAVED...\n";
    }
    else
    {
        std::cout << "\nTASK ADDED, BUT COULD NOT BE SAVED...\n";
    }
}

void completeTask(std::vector<Task>& tasks, const std::string& fileName)
{
    if (tasks.empty())
    {
        std::cout << "\nEMPTY...\n";
        return;
    }

    showTasks(tasks);

    std::size_t taskNumber;

    if (!readTaskNumber(tasks.size(), taskNumber))
    {
        return;
    }

    Task& task = tasks[taskNumber - 1];

    if (task.complete)
    {
        std::cout << "\nTASK IS ALREADY COMPLETE...\n";
        return;
    }

    task.complete = true;

    if (saveTasks(tasks, fileName))
    {
        std::cout << "\nCOMPLETED AND SAVED...\n";
    }
    else
    {
        std::cout << "\nCOMPLETED, BUT COULD NOT BE SAVED...\n";
    }
}

void deleteTask(std::vector<Task>& tasks, const std::string& fileName)
{
    if (tasks.empty())
    {
        std::cout << "\nEMPTY...\n";
        return;
    }

    showTasks(tasks);

    std::size_t taskNumber;

    if (!readTaskNumber(tasks.size(), taskNumber))
    {
        return;
    }

    tasks.erase(tasks.begin() + (taskNumber - 1));

    if (saveTasks(tasks, fileName))
    {
        std::cout << "\nDELETED AND SAVED...\n";
    }
    else
    {
        std::cout << "\nDELETED, BUT COULD NOT BE SAVED...\n";
    }
}

int main()
{
    const std::string taskFileName = "tasks.txt";
    std::vector<Task> tasks = loadTasks(taskFileName);

    setTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);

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
___________||________||___________
)";

    while (true)
    {
        std::cout << R"(
 /\_/\  
( o.o ) 
 > ^ <  
)";

        std::cout << "\n1 > VIEW TASKS\n";
        std::cout << "2 > ADD TASKS\n";
        std::cout << "3 > COMPLETE TASKS\n";
        std::cout << "4 > DELETE TASKS\n";
        std::cout << "5 > EXIT PROGRAM\n";
        std::cout << "\nSELECT OPTION: ";

        const int choice = readMenuChoice();

        switch (choice)
        {
        case 1:
            showTasks(tasks);
            break;

        case 2:
            addTask(tasks, taskFileName);
            break;

        case 3:
            completeTask(tasks, taskFileName);
            break;

        case 4:
            deleteTask(tasks, taskFileName);
            break;

        case 5:
            if (saveTasks(tasks, taskFileName))
            {
                std::cout << R"(
 /\_/\  
( X.X ) 
 > ^ <  
)";
                std::cout << "\nSAVED... CLOSING...\n";
            }
            else
            {
                std::cout << "\nCLOSING, BUT THE TASKS COULD NOT BE SAVED...\n";
            }

            return 0;

        default:
            std::cout << "\nINVALID OPTION. ENTER A NUMBER FROM 1 TO 5.\n";
        }
    }

    return 0;
}