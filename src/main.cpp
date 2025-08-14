#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <fstream>
#include <ctime>
#include <algorithm>
using namespace std;

class Task
{
public:
    string name;
    int burst_time;
    int start_time;
    int finish_time;
    int priority;
    int remaining_time;

    // Task(string name, int burst_time)
    //: name(name), burst_time(burst_time), remaining_time(burst_time), start_time(-1), finish_time(-1) {}

    Task(string name, int burst_time, int priority)
        : name(name), burst_time(burst_time), priority(priority), remaining_time(burst_time), start_time(-1), finish_time(-1) {}
};

// generate random tasks based on the input ranges
vector<Task> generateRandomTasks()
{
    int count = 5, minBurst = 1, maxBurst = 10, quantum = 3;
    bool withPriority = false;
    ifstream f("config.json");
    if (!f)
    {
        cerr << "Error: Cannot open config.json, using defaults.\n";
    }
    else
    {
        string word;
        while (f >> word)
        {
            if (word.find("num_tasks") != string::npos)
                f >> word >> count;
            else if (word.find("burst_min") != string::npos)
                f >> word >> minBurst;
            else if (word.find("burst_max") != string::npos)
                f >> word >> maxBurst;
            else if (word.find("with_priority") != string::npos)
            {
                f >> word >> word;
                withPriority = (word.find("true") != string::npos);
            }
            else if (word.find("quantum") != string::npos)
                f >> word >> quantum;
        }
    }

    // Generate tasks
    vector<Task> tasks;
    srand(time(NULL));
    for (int i = 0; i < count; i++)
    {
        string name = "P" + to_string(i + 1);
        int burst_time = (rand() % (maxBurst - minBurst + 1)) + minBurst;
        int priority = (rand() % 5) + 1;
        tasks.push_back(Task(name, burst_time, priority));
    }
    return tasks;
}

void startAlgo(const string &algo, bool first = false)
{
    ofstream f("output.json", first ? ios::trunc : ios::app);
    f << (first ? "{\n" : ",\n") << "  \"" << algo << "\": [\n";
}

void writeTask(const Task &t, bool last = false)
{
    ofstream f("output.json", ios::app);
    f << "    {\"name\":\"" << t.name << "\",\"start_time\":"
      << t.start_time << ",\"finish_time\":" << t.finish_time << "}"
      << (last ? "\n" : ",\n");
}

void endAlgo(bool last = false)
{
    fstream f("output.json", ios::in | ios::out);
    f.seekg(0, ios::end);
    streampos endPos = f.tellg();

    // Move back to find last comma
    char ch;
    streampos pos = endPos;
    while (pos > 0)
    {
        pos -= 1;
        f.seekg(pos);
        f.get(ch);
        if (ch == ',')
        {
            f.seekp(pos);
            f.put(' ');
            break;
        }
    }
    f.close();

    // Append closing bracket
    ofstream f2("output.json", ios::app);
    f2 << "  ]" << (last ? "\n}\n" : "");
}

// FCFS scheduling
void fcfs(vector<Task> &tasks)
{
    startAlgo("FCFS", true);
    int current_time = 0;
    for (Task &task : tasks)
    {
        task.start_time = current_time;
        current_time += task.burst_time;
        task.finish_time = current_time;
        writeTask(task);
        cout << task.name << ": start at " << task.start_time << ", finish at " << task.finish_time << endl;
    }
    endAlgo();
}

// Round robin scheduling
void round_robin(vector<Task> &tasks, int quantum)
{
    startAlgo("Round robin");
    queue<Task *> task_queue;
    int current_time = 0;

    for (Task &task : tasks)
    {
        task_queue.push(&task);
    }

    while (!task_queue.empty())
    {
        Task *task = task_queue.front();
        task_queue.pop();

        if (task->start_time == -1)
        {
            task->start_time = current_time;
        }
        if (task->remaining_time > quantum)
        {
            current_time += quantum;
            task->remaining_time -= quantum;
            if (task->remaining_time != 0)
                task_queue.push(task);
        }
        else
        {
            current_time += task->remaining_time;
            task->remaining_time = 0;
            task->finish_time = current_time;
            writeTask(*task);
            cout << task->name << ": start at " << task->start_time << ", finish at " << task->finish_time << endl;
        }
        if (task_queue.empty())
            break;
    }
    endAlgo();
}

// Priority Scheduling
void priority_scheduling(vector<Task> &tasks)
{
    startAlgo("Priority");
    sort(tasks.begin(), tasks.end(), [](Task &a, Task &b)
         { return a.priority < b.priority; });
    int current_time = 0;
    for (auto &task : tasks)
    {
        task.start_time = current_time;
        current_time += task.burst_time;
        task.finish_time = current_time;
        writeTask(task);
        cout << task.name << " (Priority " << task.priority << "): start at " << task.start_time << ", finish at " << task.finish_time << endl;
    }
    endAlgo(true);
}

int main()
{
    vector<Task> tasks = generateRandomTasks();
    cout << "FCFS Scheduling:" << endl;
    fcfs(tasks);
    cout << "\nRound Robin Scheduling:" << endl;
    round_robin(tasks, 2);
    cout << "\nPriority Scheduling:" << endl;
    priority_scheduling(tasks);

    return 0;
}