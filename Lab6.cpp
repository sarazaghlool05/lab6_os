#include <string>
#include <iostream>
#include <vector>
#include <sstream>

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