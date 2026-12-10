#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip> 
# include <algorithm>
#include <queue>
#include <cmath>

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
    int remaining_time;  //remaning time of the service time of the process after preemitting it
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

//preemptive algorithm
vector<ProcessResult> RR(vector<Process> processes, Policy pol)
{
    int time = 0;
    queue<Process> q;
    vector<ProcessResult> results;

    while (!processes.empty() || !q.empty())
    {
        // Add all processes that have arrived (for the first run)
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
        result.waiting_time = time - next_p.arrival_time;

        //run it until if finishes or until the quantem runs out
        int run = min(pol.q, next_p.service_time);
        //update the time
        time = time + run;
        result.remaining_time = next_p.service_time - run;
        result.finish_time = time;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        //if the process's service time is not done re insert it in the queue
        if (result.remaining_time != 0)
        {
            next_p.service_time = result.remaining_time;
            //we need to push the new processes before the preemitted one
             while (!processes.empty() && processes.front().arrival_time <= time) {
                q.push(processes.front());
                processes.erase(processes.begin());
            }
            q.push(next_p);
        }
        //add the result of this process to the results array
        results.push_back(result);
    }
    //return the array so the output function can map it into the required output format
    return results;
}

//preemptive algorithm
vector<ProcessResult> SRT(vector<Process> processes){
    int time = 0;
    vector<Process> q;
    vector<ProcessResult> results;
    while(!processes.empty() || !q.empty()){
        while(!processes.empty()){
            Process p = processes.front();
            if(p.arrival_time > time)
                break;

            q.push_back(p);
            processes.erase(processes.begin());
        }

        if(q.empty()){
            time++;
            continue;
        }
        
        stable_sort(q.begin(), q.end(), [](Process a, Process b){return a.service_time < b.service_time;});

        ProcessResult result;
        Process next_p = q.front();
        q.erase(q.begin());

        result.name = next_p.name;
        result.start_time = time;
        result.waiting_time = time - next_p.arrival_time;

        time = time + 1;

        result.remaining_time = next_p.service_time - 1;
        result.finish_time = time;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        if(result.remaining_time > 0){
            next_p.service_time = result.remaining_time;
            q.push_back(next_p);
        }
        results.push_back(result);
    }
    return results;
}

//non-preemptive algorithm
vector<ProcessResult> HRRT(vector<Process> processes){
    //RR = 1 + (WaitingTime/ ServiceTime)
    //waiting time = time - arrival time
    int time = 0;
    vector<Process> q;
    vector<ProcessResult> results;
    while(!processes.empty() || !q.empty()){
        while(!processes.empty()){
            Process p = processes.front();
            if(p.arrival_time > time)
                break;

            q.push_back(p);
            processes.erase(processes.begin());
        }

        if(q.empty()){
            time++;
            continue;
        }

        double max = 1 + ((double)(time - q[0].arrival_time) / q[0].service_time);
        int max_index = 0;
        for(int i = 0; i < q.size(); i++){
            double rr = 1 + ((double)(time - q[i].arrival_time) / q[i].service_time);
            if(max < rr){
                max = rr;
                max_index = i;
            }
        }

        ProcessResult result;
        Process next_p = q[max_index];
        q.erase(q.begin() + max_index);

        result.name = next_p.name;
        result.start_time = time;
        result.waiting_time = time - next_p.arrival_time;

        time = time + next_p.service_time;

        result.remaining_time = 0;
        result.finish_time = time;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        results.push_back(result);
    }
    return results;
}

//preemitive algorithm
vector <ProcessResult> FB2i(vector<Process> processes){
    int time = 0;
    int flag = 1; //gets sets when all queues are empty
    vector<vector<Process>> q(1);   // starts with level q[0]
    vector<ProcessResult> results;
    while(!processes.empty() || flag){
        while(!processes.empty()){
            Process p = processes.front();
            if(p.arrival_time > time)
                break;

            q[0].push_back(p);
            processes.erase(processes.begin());
            flag = 1;
        }

        int next_q = -1;
        for(int i = 0; i < q.size(); i++){
            if (!q[i].empty()){
                next_q = i;
                break;
            }
        }

        //if index == -1 then all the queues are empty
        if(next_q == -1){
            time++;
            flag = 0;
            continue;
        }

        ProcessResult result;
        Process next_p = q[next_q].front();
        q[next_q].erase(q[next_q].begin());

        result.name = next_p.name;
        result.start_time = time;
        result.waiting_time = time - next_p.arrival_time;

        int quantum = pow(2, next_q);
        int run = min(quantum, next_p.service_time);

        time = time + run;
        result.remaining_time = next_p.service_time - run;
        result.finish_time = time;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        if(result.remaining_time > 0){
            next_p.service_time = result.remaining_time;
            //increase the levels by 1
            if(next_q + 1 >= q.size()){
                q.resize(q.size() + 1); 
            }
            // add new arrivals first
            while(!processes.empty() && processes.front().arrival_time <= time){
                q[0].push_back(processes.front());
                processes.erase(processes.begin());
            }
            q[next_q + 1].push_back(next_p);
            flag = 1;
        }
        results.push_back(result);
    }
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