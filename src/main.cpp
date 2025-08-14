#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Task
{
public:
    string name;
    int burst_time;
    int start_time;
    int finish_time;

    Task(string name, int burst_time)
        : name(name), burst_time(burst_time), start_time(-1), finish_time(-1) {}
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

int main()
{
    vector<Task> tasks = {
        Task("Task1", 5),
        Task("Task2", 3),
        Task("Task3", 8)};

    cout << "FCFS Scheduling:" << endl;
    fcfs(tasks);

    return 0;
}