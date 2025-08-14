#include <iostream>
#include <vector>
#include <string>
#include <queue>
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

    Task(string name, int burst_time, int priority)
        : name(name), burst_time(burst_time), priority(priority), remaining_time(burst_time), start_time(-1), finish_time(-1) {}
};

// generate random tasks based on user input
vector<Task> generateRandomTasks()
{
    int count, minBurst, maxBurst;
    cout << "Enter number of tasks: ";
    cin >> count;
    cout << "Enter minimum burst time: ";
    cin >> minBurst;
    cout << "Enter maximum burst time: ";
    cin >> maxBurst;

    vector<Task> tasks;
    srand(time(NULL));
    for (int i = 0; i < count; i++)
    {
        string name = "P" + to_string(i + 1);
        int burst_time = (rand() % (maxBurst - minBurst + 1)) + minBurst;
        int priority = (rand() % 5) + 1; // Random priority 1-5
        tasks.push_back(Task(name, burst_time, priority));
    }
    return tasks;
}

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
        task_queue.push(&task);

    while (!task_queue.empty())
    {
        Task *task = task_queue.front();
        task_queue.pop();

        if (task->start_time == -1)
            task->start_time = current_time;

        if (task->remaining_time > quantum)
        {
            current_time += quantum;
            task->remaining_time -= quantum;
            task_queue.push(task);
        }
        else
        {
            current_time += task->remaining_time;
            task->remaining_time = 0;
            task->finish_time = current_time;
            cout << task->name << ": start at " << task->start_time << ", finish at " << task->finish_time << endl;
        }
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

void printMetrics(const vector<Task> &tasks)
{
    double totalTAT = 0, totalWT = 0, totalRT = 0;
    int n = tasks.size();

    for (const auto &t : tasks)
    {
        int tat = t.finish_time; // Arrival = 0
        int wt = tat - t.burst_time;
        int rt = t.start_time; // Arrival = 0

        totalTAT += tat;
        totalWT += wt;
        totalRT += rt;
    }

    cout << "\nMetrics:\n";
    cout << "Average Turnaround Time: " << totalTAT / n << endl;
    cout << "Average Waiting Time:    " << totalWT / n << endl;
    cout << "Average Response Time:   " << totalRT / n << endl;
}

int main()
{
    vector<Task> tasks = generateRandomTasks();

    cout << "\nFCFS Scheduling:" << endl;
    fcfs(tasks);
    printMetrics(tasks);

    cout << "\nRound Robin Scheduling:" << endl;
    int Q;
    cout << "Enter Quantum for Round Robin: ";
    cin >> Q;
    cout << endl;
    // Reset remaining time for RR
    for (auto &t : tasks)
        t.remaining_time = t.burst_time, t.start_time = -1, t.finish_time = -1;
    round_robin(tasks, Q);
    printMetrics(tasks);

    cout << "\nPriority Scheduling:" << endl;
    // Reset start/finish for priority
    for (auto &t : tasks)
        t.start_time = -1, t.finish_time = -1;
    priority_scheduling(tasks);
    printMetrics(tasks);

    return 0;
}
