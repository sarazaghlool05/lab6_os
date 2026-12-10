struct Policy {
    int id;
    int q;
};

struct Process {
    int name;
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

int main() {
    Input input;

    string line;

    // 1. Read output mode
    getline(cin, input.mode);

    // 2. Read scheduling policies
    getline(cin, line);
    config.policies = parsePolicies(line);

    // 3. Read last simulation instant
    getline(cin, line);
    config.lastInstant = stoi(line);

    // 4. Read number of processes
    getline(cin, line);
    config.processCount = stoi(line);

    // Determine the process input format
    bool aging = false;

    for (const Policy& p : config.policies) {
        if (p.id == 8) {
            aging = true;
        }
    }

    // 5. Read process descriptions
    for (int i = 0; i < config.processCount; i++) {
        getline(cin, line);

        Process p = parseProcess(line, aging);

        config.processes.push_back(p);
    }

    // For now, inspect the parsed information
    cerr << "Mode: " << config.mode << endl;
    cerr << "Policies: " << config.policies.size() << endl;
    cerr << "Processes: " << config.processes.size() << endl;

    return 0;
}