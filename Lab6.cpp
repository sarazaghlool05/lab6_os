#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip> 
# include <algorithm>
#include <queue>

using namespace std;

struct Policy {
    int id;
    int q;
};

struct Process {
    char name;
    int arrival_time;
    int service_time;
    int priority;
};

struct Input{
    string mode;
    vector<Policy> policies;
    int last_instant;
    int num_processes;
    vector<Process> processes;
};

struct ProcessResult {
    char name;
    int start_time; // when it first gets the cpu
    int finish_time; // when it finishes execution
    int waiting_time; // time spent waiting in the ready queue
    int turnaround_time; // total time from arrival to finish (waiting+service)
    int remaining_time;
};

bool compareArrival(Process a, Process b) {
    return a.arrival_time < b.arrival_time;
}

vector <ProcessResult> FCFS(vector<Process> processes){

    vector <ProcessResult> results;

    // sort processes by arrival time
    stable_sort(processes.begin(), processes.end(), compareArrival);

    // set current time to 0
    int current_time = 0;

    for (size_t i = 0; i < processes.size(); i++) {
        ProcessResult result;
        result.name = processes[i].name;

        // if the process arrives after the current time, move current time to arrival time
        if (processes[i].arrival_time > current_time) {
            current_time = processes[i].arrival_time;
        }

        result.start_time = current_time;
        result.finish_time = current_time + processes[i].service_time;
        result.waiting_time = result.start_time - processes[i].arrival_time;
        result.turnaround_time = result.finish_time - processes[i].arrival_time;

        // update current time to finish time of this process
        current_time = result.finish_time;

        results.push_back(result);
    }

    return results;
}

vector<ProcessResult> RR(vector<Process> processes, Policy pol)
{
    int time = 0;
    queue<Process> q;
    vector<ProcessResult> results;

    while (!processes.empty() || !q.empty())
    {
        // Add all processes that have arrived 
        while (!processes.empty())
        {
            Process p = processes.front();
            if (p.arrival_time > time)
                break;

            q.push(p);
            processes.erase(processes.begin());
        }

        // No process is ready, so jump to the next arrival time
        if (q.empty())
        {
            time = processes.front().arrival_time;
            continue;
        }

        //take the first process to be ready out of the queue
        ProcessResult result;
        Process next_p = q.front();
        q.pop();
        result.name = next_p.name;
        result.start_time = time;

        //run it until if finishes or until the quantem runs out
        int run = min(pol.q, next_p.service_time);
        //update the time
        time = time + run;
        result.remaining_time = next_p.service_time - run;
        result.finish_time = time;

        //if the process's service time is not done re insert it in the queue
        if (result.remaining_time != 0)
        {
            next_p.service_time = result.remaining_time;
            q.push(next_p);
        }
        //add the result of this process to the results array
        results.push_back(result);
    }
    //return the array so the output function can map it into the required output format
    return results;
}



Input input_parser()
{
    Input in;
    cin >> in.mode;

    string policiesLine;
    cin >> policiesLine;

    cin >> in.last_instant;
    cin >> in.num_processes;

    // policies parsing will go here
    stringstream ss(policiesLine);      //stringstream let's us treat an string like it's an input (cin)
    string policy;
    while (getline(ss, policy, ','))
    {
        stringstream policyStream(policy);
        string id;
        string q;

        //if we had 8-2
        getline(policyStream, id, '-');  //gets 8
        getline(policyStream, q, '-');  //gets 2

        Policy p;
        size_t dash = policy.find('-'); //there is a dash -> get the parameters, no dash -> put q = 0
        if (dash == string::npos) //string:npos = not found
        {
            p.id = stoi(policy);
            p.q = 0;
        }
        else
        {
            p.id = stoi(policy.substr(0, dash));
            p.q = stoi(policy.substr(dash + 1));
        }

        in.policies.push_back(p); //insert policy in the vector
    }

    // process parsing will go here
    for(int i = 0; i < in.num_processes; i++){
        string line;
        cin >> line;
        stringstream ss(line);
        string name;
        string arrival;
        string service;

        getline(ss, name, ',');
        getline(ss, arrival, ',');
        getline(ss, service, ',');

        Process p;
        p.name = name[0];
        p.arrival_time = stoi(arrival);
        p.service_time = stoi(service);

        in.processes.push_back(p);
    }

    return in;
}