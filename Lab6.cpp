#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip> 
#include <algorithm>
#include <queue>
#include <cmath>
#include <iomanip>

using namespace std;

struct Policy {
    int id; // policy number (1-8)
    int q; // quantum, 0 if not needed
};

struct Process {
    char name;
    int arrival_time;
    int service_time;
    int priority; // only used by Aging
};

struct Input {
    string mode; // "trace" or "stats"
    vector<Policy> policies;
    int last_instant;
    int num_processes;
    vector<Process> processes;
};

struct ProcessResult {
    char name;
    int start_time; // first time it gets the CPU (-1 = never ran)
    int finish_time; // -1 = not finished
    int waiting_time; // turnaround - service
    int turnaround_time; // finish - arrival
    int remaining_time; // service time left (SRT, FB)
};

// FCFS: non-preemptive, processes run in order of arrival
vector<ProcessResult> FCFS(vector<Process> processes, int last_instant, vector<int>& running)
{
    int n = processes.size();
    vector<ProcessResult> results(n);
    running.assign(last_instant, -1);

    // sort indices by arrival so results stay in input order
    vector<int> order(n);
    for (int i = 0; i < n; i++)
        order[i] = i;
    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return processes[a].arrival_time < processes[b].arrival_time;
    });

    int current_time = 0;

    for (int i = 0; i < n; i++) {
        int idx = order[i];
        ProcessResult &result = results[idx];
        result.name = processes[idx].name;

        // CPU is idle until the process arrives
        if (processes[idx].arrival_time > current_time)
            current_time = processes[idx].arrival_time;

        result.start_time = current_time;
        result.finish_time = current_time + processes[idx].service_time;
        result.waiting_time = result.start_time - processes[idx].arrival_time;
        result.turnaround_time = result.finish_time - processes[idx].arrival_time;

        for (int t = result.start_time; t < result.finish_time && t < last_instant; t++)
            running[t] = processes[idx].name;

        current_time = result.finish_time;
    }

    return results;
}

//preemptive algorithm
vector<ProcessResult> RR(vector<Process> processes, Policy pol, vector<int>& running)
{
    stable_sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival_time < b.arrival_time;
    }); 

    int time = 0;
    queue<Process> q;
    vector<ProcessResult> results;

    while ((!processes.empty() || !q.empty()) && time < (int)running.size())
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
        int run = min({pol.q, next_p.service_time, (int)running.size() - time});

        //update the time
        //update the time
        time = time + run;
        result.remaining_time = next_p.service_time - run;
        result.finish_time = (result.remaining_time == 0) ? time : -1;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        // Mark this process as running during this time slice
        // We use next_p.name here, so printTrace should compare names.
        for (int t = result.start_time;
             t < result.finish_time && t < running.size();
             t++)
        {
            running[t] = next_p.name;
        }

        //if the process's service time is not done re insert it in the queue
        if (result.remaining_time != 0)
        {
            next_p.service_time = result.remaining_time;

            //we need to push the new processes before the preemitted one
            while (!processes.empty() &&
                   processes.front().arrival_time <= time)
            {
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

//Non-preemptive algorithm
vector<ProcessResult> SPN(vector<Process> processes, vector<int>& running){
    
    stable_sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival_time < b.arrival_time;
    });
    
    int time = 0;
    vector<Process> q;
    vector<ProcessResult> results;

    while((!processes.empty() || !q.empty()) && time < (int)running.size()){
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
        
        stable_sort(q.begin(), q.end(),
            [](Process a, Process b){
                return a.service_time < b.service_time;
            });

        ProcessResult result;
        Process next_p = q.front();
        q.erase(q.begin());

        result.name = next_p.name;
        result.start_time = time;
        result.waiting_time = time - next_p.arrival_time;

        time = time + next_p.service_time;

        result.remaining_time = 0;
        result.finish_time = time;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        // Mark this process as running for its whole execution
        for (int t = result.start_time;
             t < result.finish_time && t < running.size();
             t++)
        {
            running[t] = next_p.name;
        }

        results.push_back(result);
    }

    return results;
}

// SRT: preemptive, runs the process with the least remaining time
// tie -> the one that arrived earlier
vector<ProcessResult> SRT(vector<Process> processes, int last_instant, vector<int>& running)
{
    int n = processes.size();
    vector<ProcessResult> results(n);

    for (int i = 0; i < n; i++) {
        results[i].remaining_time = processes[i].service_time;
        results[i].name = processes[i].name;
        results[i].start_time = -1;
        results[i].finish_time = -1;
        results[i].waiting_time = 0;
        results[i].turnaround_time = 0;
    }

    running.assign(last_instant, -1);

    for (int t = 0; t < last_instant; t++) {
        // pick the arrived, unfinished process with the least remaining time
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= t && results[i].remaining_time > 0) {
                if (best == -1 ||
                    results[i].remaining_time < results[best].remaining_time ||
                    (results[i].remaining_time == results[best].remaining_time &&
                     processes[i].arrival_time < processes[best].arrival_time)) {
                    best = i;
                }
            }
        }

        if (best == -1)
            continue;   // CPU idle

        running[t] = processes[best].name;
        if (results[best].start_time == -1)
            results[best].start_time = t;

        results[best].remaining_time--;

        if (results[best].remaining_time == 0) {
            results[best].finish_time = t + 1;
            results[best].turnaround_time = results[best].finish_time - processes[best].arrival_time;
            results[best].waiting_time = results[best].turnaround_time - processes[best].service_time;
        }
    }

    return results;
}

//non-preemptive algorithm
vector<ProcessResult> HRRN(vector<Process> processes, vector<int>& running){
    
    stable_sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival_time < b.arrival_time;
    });
    
    //RR = 1 + (WaitingTime/ ServiceTime)
    //waiting time = time - arrival time
    int time = 0;
    vector<Process> q;
    vector<ProcessResult> results;

    while((!processes.empty() || !q.empty()) && time < (int)running.size()){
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

        // Mark this process as running during its execution
        for(int t = result.start_time;
            t < result.finish_time && t < running.size();
            t++)
        {
            running[t] = result.name;
        }

        results.push_back(result);
    }

    return results;
}

// FB-1: multilevel feedback, quantum 1
// new arrivals go to level 0; after each run a process is demoted
// one level, unless no other process is ready
vector<ProcessResult> FB1(vector<Process> processes, int last_instant, vector<int>& running)
{
    int n = processes.size();
    vector<int> level(n, 0);
    vector<ProcessResult> results(n);

    for (int i = 0; i < n; i++) {
        results[i].remaining_time = processes[i].service_time;
        results[i].name = processes[i].name;
        results[i].start_time = -1;
        results[i].finish_time = -1;
        results[i].waiting_time = 0;
        results[i].turnaround_time = 0;
    }

    running.assign(last_instant, -1);

    vector<queue<int>> queues(1); // queues[k] = ready queue of level k
    int last = -1; // process that ran last tick and isn't finished

    for (int t = 0; t < last_instant; t++) {
        // new arrivals enter level 0
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time == t) {
                level[i] = 0;
                queues[0].push(i);
            }
        }

        // put back the process that just ran
        if (last != -1) {
            bool othersReady = false;
            for (auto &q : queues)
                if (!q.empty()) { othersReady = true; break; }

            if (othersReady)
                level[last]++; // demote only if someone else is waiting

            if (level[last] >= (int)queues.size())
                queues.resize(level[last] + 1);
            queues[level[last]].push(last);
            last = -1;
        }

        // pick from the highest non-empty queue
        int current = -1;
        for (auto &q : queues) {
            if (!q.empty()) {
                current = q.front();
                q.pop();
                break;
            }
        }

        if (current == -1)
            continue; // CPU idle

        running[t] = processes[current].name;
        if (results[current].start_time == -1)
            results[current].start_time = t;

        results[current].remaining_time--;

        if (results[current].remaining_time == 0) {
            results[current].finish_time = t + 1;
            results[current].turnaround_time = results[current].finish_time - processes[current].arrival_time;
            results[current].waiting_time = results[current].turnaround_time - processes[current].service_time;
        } else {
            last = current;
        }
    }

    return results;
}

//preemitive algorithm
vector <ProcessResult> FB2i(vector<Process> processes, vector<int>& running){
    
    stable_sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrival_time < b.arrival_time;
    });

    int time = 0;
    int flag = 1; //gets sets when all queues are empty
    vector<vector<Process>> q(1);   // starts with level q[0]
    vector<ProcessResult> results;
    while((!processes.empty() || flag) && time < (int)running.size()){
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
        int run = min({quantum, next_p.service_time, (int)running.size() - time});

        time = time + run;
        result.remaining_time = next_p.service_time - run;
        result.finish_time = (result.remaining_time == 0) ? time : -1;
        result.turnaround_time = result.waiting_time + next_p.service_time;

        // Mark this process as running during its execution
        for(int t = result.start_time;
            t < time && t < (int)running.size();
            t++)
        {
            running[t] = result.name;
        }

        if(result.remaining_time > 0){
            next_p.service_time = result.remaining_time;
            // add new arrivals first
            while(!processes.empty() && processes.front().arrival_time <= time){
                q[0].push_back(processes.front());
                processes.erase(processes.begin());
            }
            // only demote if another process is waiting in any queue
            bool others_ready = false;
            for (size_t i = 0; i < q.size(); i++) {
                if (!q[i].empty()) {
                    others_ready = true;
                    break;
                }
            }
            int target_q = others_ready ? (next_q + 1) : next_q;
            if(target_q >= (int)q.size()){
                q.resize(target_q + 1); 
            }
            q[target_q].push_back(next_p);
            flag = 1;
        }
        results.push_back(result);
    }
    return results;
}

// Aging: every q units, ready processes get priority + 1
// the running one is reset to its initial priority, then the highest priority runs
// tie -> the one waiting longest. Processes never finish.
vector<ProcessResult> Aging(vector<Process> processes, int last_instant, int q, vector<int>& running)
{
    int n = processes.size();
    vector<ProcessResult> results(n);
    vector<int> priority(n); // current priority
    vector<bool> inReady(n, false); // waiting in the ready list?
    vector<int> joinOrder(n, 0); // smaller = waiting longer
    int joinCounter = 0;

    for (int i = 0; i < n; i++) {
        results[i].name = processes[i].name;
        results[i].start_time = -1;
        results[i].finish_time = -1;
        results[i].waiting_time = 0;
        results[i].turnaround_time = 0;
        priority[i] = processes[i].priority;
    }

    running.assign(last_instant, -1);

    int current = -1; // running process
    int used = 0; // time used of its quantum

    for (int t = 0; t < last_instant; t++) {
        // new arrivals join the ready list
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time == t) {
                priority[i] = processes[i].priority;
                inReady[i] = true;
                joinOrder[i] = joinCounter++;
            }
        }

        // scheduler runs when CPU is free or quantum is over
        if (current == -1 || used == q) {
            // age the ready processes
            for (int i = 0; i < n; i++)
                if (inReady[i])
                    priority[i]++;

            // reset the running process and put it back
            if (current != -1) {
                priority[current] = processes[current].priority;
                inReady[current] = true;
                joinOrder[current] = joinCounter++;
                current = -1;
            }

            // pick the highest priority
            int best = -1;
            for (int i = 0; i < n; i++) {
                if (!inReady[i])
                    continue;
                if (best == -1 ||
                    priority[i] > priority[best] ||
                    (priority[i] == priority[best] && joinOrder[i] < joinOrder[best])) {
                    best = i;
                }
            }

            if (best != -1) {
                inReady[best] = false;
                current = best;
                used = 0;
            }
        }

        if (current == -1)
            continue;

        running[t] = processes[current].name;
        if (results[current].start_time == -1)
            results[current].start_time = t;
        used++;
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

    // policies parsing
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

    // process parsing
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
        p.priority = stoi(service);

        in.processes.push_back(p);
    }

    return in;
}

void printPolicyName(int id) {
    switch (id) {
        case 1: cout << "FCFS"; break;
        case 2: cout << "RR";   break;
        case 3: cout << "SPN";  break;
        case 4: cout << "SRT";  break;
        case 5: cout << "HRRN"; break;
        case 6: cout << "FB-1"; break;
        case 7: cout << "FB-2i"; break;
        case 8: cout << "Aging"; break;
        default: cout << "Unknown policy"; break;
    }
}

void printTrace(vector<Process> processes, vector<ProcessResult> results, vector<int> running, Policy pol, int last_instant)
{
    printPolicyName(pol.id);
    // RR also needs its quantum in the policy name
    if(pol.id == 2)
        cout << "-" << pol.q;

    //pad the policy name to 6 characters
    int name_length = 4;                          // FCFS, HRRN, FB-1
    if(pol.id == 2) name_length = 3 + to_string(pol.q).size();
    if(pol.id == 3 || pol.id == 4) name_length = 3;   // SPN, SRT
    if(pol.id == 7 || pol.id == 8) name_length = 5;   // FB-2i, Aging
    for(int i = name_length; i < 6; i++)
        cout << " ";

    // Print the timeline
    for(int i = 0; i <= last_instant; i++)        // CHANGED: <=
        cout << i % 10 << " "; //from 0 to 9
    cout << '\n';

    // Print the separator line
    // Each time unit takes 2 characters: "*|" or ".|" or " |"
    int line_length = 8 + (last_instant * 2);
    for(int i = 0; i < line_length; i++)
        cout << "-";
    cout << '\n';

    // Print one row for every process
    for(int i = 0; i < processes.size(); i++)
    {
        cout << processes[i].name << "     |";

        // Find the final finish time of this process
        int finish_time = 0;
        for(int j = 0; j < results.size(); j++)
        {
            if(results[j].name == processes[i].name)
                finish_time = results[j].finish_time;
        }

        // Print the state of the process at every time unit
        for(int t = 0; t < last_instant; t++)
        {
            // The process has not arrived yet
            if(t < processes[i].arrival_time){
                cout << " |";
            }
            // The process has already finished
            else if(finish_time != -1 && t >= finish_time){   //-1 = never finishes (Aging)
                cout << " |";
            }
            // The process is running at this time
            else if(t < running.size() && running[t] == processes[i].name){
                cout << "*|";
            }
            // The process has arrived but is waiting
            else{
                cout << ".|";
            }
        }
        cout << " \n";                           
    }
    // Print the bottom separator line
    for(int i = 0; i < line_length; i++)
        cout << "-";
    cout << "\n\n";                              
}

void printStats(vector<Process> processes, vector<ProcessResult> results, Policy pol){

    vector<int> turnarounds;
    vector<double> normturns;
    vector<int> finishes;

    printPolicyName(pol.id);

    if (pol.id == 2)
        cout << "-" << pol.q;

    cout << '\n';

    // Calculate values
    for(int i = 0; i < processes.size(); i++){

        Process p = processes[i];

        vector<ProcessResult> result_per_process;

        //get all results of this process
        for(int j = 0; j < results.size(); j++){
            if(p.name == results[j].name)
                result_per_process.push_back(results[j]);
        }

        int finish_time = result_per_process[result_per_process.size() - 1].finish_time; //the last result is when the process finished

        int turnaround_time = finish_time - p.arrival_time;
        int waiting_time = turnaround_time - p.service_time;
        double normturn = (double)turnaround_time / p.service_time;

        finishes.push_back(finish_time);
        turnarounds.push_back(turnaround_time);
        normturns.push_back(normturn);
    }

    // Calculate means
    double turnaround_mean = 0;
    for(int i = 0; i < turnarounds.size(); i++)
        turnaround_mean += turnarounds[i];
    turnaround_mean /= turnarounds.size();

    double normturn_mean = 0;
    for(int i = 0; i < normturns.size(); i++)
        normturn_mean += normturns[i];
    normturn_mean /= normturns.size();


    // Printing
    cout << fixed << setprecision(2);   // set once, stays in effect

    cout << "Process    |";
    for(size_t i = 0; i < processes.size(); i++)
        cout << "  " << processes[i].name << "  |";
    cout << '\n';

    cout << "Arrival    |";
    for(size_t i = 0; i < processes.size(); i++)
        cout << setw(3) << processes[i].arrival_time << "  |";
    cout << '\n';

    cout << "Service    |";
    for(size_t i = 0; i < processes.size(); i++)
        cout << setw(3) << processes[i].service_time << "  |";
    cout << " Mean|\n";

    cout << "Finish     |";
    for(size_t i = 0; i < finishes.size(); i++)
        cout << setw(3) << finishes[i] << "  |";
    cout << "-----|\n";

    cout << "Turnaround |";
    for(size_t i = 0; i < turnarounds.size(); i++)
        cout << setw(3) << turnarounds[i] << "  |";
    cout << setw(5) << turnaround_mean << "|\n";

    cout << "NormTurn   |";
    for(size_t i = 0; i < normturns.size(); i++)
        cout << setw(5) << normturns[i] << "|";
    cout << setw(5) << normturn_mean << "|\n";
    cout << '\n';
}

int main()
{
    Input in = input_parser();

    for(int i = 0; i < in.policies.size(); i++)
    {
        Policy pol = in.policies[i];

        vector<ProcessResult> results;
        vector<int> running(in.last_instant, -1);

        switch(pol.id){
            case 1: results = FCFS(in.processes, in.last_instant, running); break;
            case 2: results = RR(in.processes, pol, running); break;
            case 3: results = SPN(in.processes, running); break;
            case 4: results = SRT(in.processes, in.last_instant, running); break;
            case 5: results = HRRN(in.processes, running); break;
            case 6: results = FB1(in.processes, in.last_instant, running); break;
            case 7: results = FB2i(in.processes, running); break;
            case 8: results = Aging(in.processes, in.last_instant, pol.q, running); break;
        }

        if(in.mode == "trace")
            printTrace(in.processes, results, running, pol, in.last_instant);
        else
            printStats(in.processes, results, pol);
    }

    return 0;
}