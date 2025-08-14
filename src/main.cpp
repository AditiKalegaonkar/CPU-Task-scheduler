#include <iostream>
#include <vector>
#include <string>
#include <queue>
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

    Task(string name, int burst_time)
        : name(name), burst_time(burst_time), remaining_time(burst_time), start_time(-1), finish_time(-1) {}

    Task(string name, int burst_time, int priority)
        : name(name), burst_time(burst_time), priority(priority), remaining_time(burst_time), start_time(-1), finish_time(-1) {}
};

// FCFS scheduling
void fcfs(vector<Task> &tasks)
{
    int current_time = 0;
    for (Task &task : tasks)
    {
        task.start_time = current_time;
        current_time += task.burst_time;
        task.finish_time = current_time;
        cout << task.name << ": start at " << task.start_time << ", finish at " << task.finish_time << endl;
    }
}

// Round robin scheduling
void round_robin(vector<Task> &tasks, int quantum)
{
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
            cout << task->name << ": start at " << task->start_time << ", finish at " << task->finish_time << endl;
        }
        if (task_queue.empty())
            break;
    }
}

// Priority Scheduling

void priority_scheduling(vector<Task> &tasks)
{
    sort(tasks.begin(), tasks.end(), [](Task &a, Task &b)
         { return a.priority < b.priority; });
    int current_time = 0;
    for (auto &task : tasks)
    {
        task.start_time = current_time;
        current_time += task.burst_time;
        task.finish_time = current_time;
        cout << task.name << " (Priority " << task.priority << "): start at " << task.start_time << ", finish at " << task.finish_time << endl;
    }
}

int main()
{
    vector<Task> tasks1 = {
        Task("Task1", 5),
        Task("Task2", 3),
        Task("Task3", 8)};

    cout << "FCFS Scheduling:" << endl;
    fcfs(tasks1);

    vector<Task> tasks2 = {
        Task("Task1", 5),
        Task("Task2", 3),
        Task("Task3", 8)};
    cout << "\nRound Robin Scheduling:" << endl;
    round_robin(tasks2, 2);

    vector<Task> tasks3 = {
        Task("Task1", 5, 3),
        Task("Task2", 3, 1),
        Task("Task3", 8, 2)};
    cout << "\nPriority Scheduling:" << endl;
    priority_scheduling(tasks3);

    return 0;
}