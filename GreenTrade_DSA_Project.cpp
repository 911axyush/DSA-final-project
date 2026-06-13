
#include <iostream>
#include <unordered_map>
#include <stack>
#include <queue>
#include <vector>
#include <algorithm>
#include <string>
#include <climits>
using namespace std;

// ---------------- COMPANY DIRECTORY ----------------
struct Company {
    int id;
    string name;
    double carbonBalance;
};

unordered_map<int, Company> companies;

// ---------------- TRADE UNDO ----------------
struct Trade {
    int fromID;
    int toID;
    double credits;
};

stack<Trade> tradeHistory;

// ---------------- ORDER LINE ----------------
queue<string> orderQueue;

// ---------------- CERTIFICATES ----------------
unordered_map<string, string> certificates;

// ---------------- PROJECTS ----------------
struct Project {
    string name;
    string type;
    int impactScore;
    int creditRating;
    double investment;
};

vector<Project> projects;

// ---------------- GRAPH ----------------
const int MAXN = 20;
vector<pair<int,int>> graph[MAXN];
vector<string> entityNames;
unordered_map<string,int> entityIndex;

// --------------------------------------------------

void addCompany() {
    Company c;
    cout << "Enter Company ID: ";
    cin >> c.id;

    cin.ignore();
    cout << "Enter Company Name: ";
    getline(cin, c.name);

    cout << "Enter Carbon Credit Balance: ";
    cin >> c.carbonBalance;

    companies[c.id] = c;

    cout << "Company Added Successfully!\n";
}

void searchCompany() {
    int id;
    cout << "Enter Company ID: ";
    cin >> id;

    if(companies.count(id)) {
        Company c = companies[id];

        cout << "\nID: " << c.id;
        cout << "\nName: " << c.name;
        cout << "\nBalance: " << c.carbonBalance << " credits\n";
    }
    else {
        cout << "Company Not Found!\n";
    }
}

void performTrade() {
    int fromID,toID;
    double credits;

    cout << "From Company ID: ";
    cin >> fromID;

    cout << "To Company ID: ";
    cin >> toID;

    cout << "Credits Transfer: ";
    cin >> credits;

    if(!companies.count(fromID) || !companies.count(toID)) {
        cout << "Invalid Company ID!\n";
        return;
    }

    if(companies[fromID].carbonBalance < credits) {
        cout << "Insufficient Credits!\n";
        return;
    }

    companies[fromID].carbonBalance -= credits;
    companies[toID].carbonBalance += credits;

    tradeHistory.push({fromID,toID,credits});

    cout << "Trade Completed!\n";
}

void undoTrade() {
    if(tradeHistory.empty()) {
        cout << "No Trade To Undo!\n";
        return;
    }

    Trade t = tradeHistory.top();
    tradeHistory.pop();

    companies[t.fromID].carbonBalance += t.credits;
    companies[t.toID].carbonBalance -= t.credits;

    cout << "Last Trade Reversed Successfully!\n";
}

void addOrder() {
    cin.ignore();

    string order;
    cout << "Enter Buy/Sell Order: ";
    getline(cin, order);

    orderQueue.push(order);

    cout << "Order Added!\n";
}

void processOrder() {
    if(orderQueue.empty()) {
        cout << "No Pending Orders!\n";
        return;
    }

    cout << "Processing: " << orderQueue.front() << endl;

    orderQueue.pop();
}

void addCertificate() {
    string regNo,status;

    cout << "Registration Number: ";
    cin >> regNo;

    cout << "Status (Verified/Pending): ";
    cin >> status;

    certificates[regNo] = status;

    cout << "Certificate Added!\n";
}

void verifyCertificate() {
    string regNo;

    cout << "Enter Registration Number: ";
    cin >> regNo;

    if(certificates.count(regNo))
        cout << "Status: " << certificates[regNo] << endl;
    else
        cout << "Certificate Not Found!\n";
}

void addProject() {
    Project p;

    cin.ignore();

    cout << "Project Name: ";
    getline(cin,p.name);

    cout << "Project Type: ";
    getline(cin,p.type);

    cout << "Impact Score: ";
    cin >> p.impactScore;

    cout << "Credit Rating: ";
    cin >> p.creditRating;

    cout << "Required Investment: ";
    cin >> p.investment;

    projects.push_back(p);

    cout << "Project Added!\n";
}

void sortProjects() {
    sort(projects.begin(), projects.end(),
    [](Project a, Project b) {
        return a.impactScore > b.impactScore;
    });

    cout << "\nProjects Sorted By Impact Score\n\n";

    for(auto &p : projects) {
        cout << p.name
             << " | Impact: " << p.impactScore
             << " | Rating: " << p.creditRating
             << " | Investment: " << p.investment
             << endl;
    }
}

void addEntity() {
    cin.ignore();

    string name;
    cout << "Entity Name: ";
    getline(cin,name);

    entityIndex[name] = entityNames.size();
    entityNames.push_back(name);

    cout << "Entity Added!\n";
}

void addTradeLink() {
    cin.ignore();

    string u,v;
    int fee;

    cout << "From Entity: ";
    getline(cin,u);

    cout << "To Entity: ";
    getline(cin,v);

    cout << "Trading Fee: ";
    cin >> fee;

    if(!entityIndex.count(u) || !entityIndex.count(v)) {
        cout << "Entity Not Found!\n";
        return;
    }

    int a = entityIndex[u];
    int b = entityIndex[v];

    graph[a].push_back({b,fee});
    graph[b].push_back({a,fee});

    cout << "Trade Link Added!\n";
}

void bestTradeRoute() {
    cin.ignore();

    string source,destination;

    cout << "Source Entity: ";
    getline(cin,source);

    cout << "Destination Entity: ";
    getline(cin,destination);

    if(!entityIndex.count(source) || !entityIndex.count(destination)) {
        cout << "Entity Not Found!\n";
        return;
    }

    int n = entityNames.size();

    vector<int> dist(n,INT_MAX);
    vector<int> visited(n,0);

    int src = entityIndex[source];
    int dest = entityIndex[destination];

    dist[src] = 0;

    for(int i=0;i<n;i++) {
        int u=-1;

        for(int j=0;j<n;j++) {
            if(!visited[j] && (u==-1 || dist[j]<dist[u]))
                u=j;
        }

        if(dist[u]==INT_MAX)
            break;

        visited[u]=1;

        for(auto edge : graph[u]) {
            int v=edge.first;
            int w=edge.second;

            if(dist[u]+w<dist[v])
                dist[v]=dist[u]+w;
        }
    }

    if(dist[dest]==INT_MAX)
        cout<<"No Route Exists!\n";
    else
        cout<<"Lowest Fee Route Cost: "<<dist[dest]<<endl;
}

void portfolioBuilder() {
    double budget;

    cout << "Enter Total Budget: ";
    cin >> budget;

    cout << "\nRecommended Green Portfolio\n";

    cout << "Solar Projects: " << budget*0.40 << endl;
    cout << "Wind Projects: " << budget*0.30 << endl;
    cout << "Reforestation Projects: " << budget*0.30 << endl;
}

int main() {

    int choice;

    do {
        cout << "\n========== GreenTrade Carbon Exchange ==========\n";
        cout << "1. Add Company\n";
        cout << "2. Search Company\n";
        cout << "3. Perform Trade\n";
        cout << "4. Undo Last Trade\n";
        cout << "5. Add Order\n";
        cout << "6. Process Order\n";
        cout << "7. Add Certificate\n";
        cout << "8. Verify Certificate\n";
        cout << "9. Add Project\n";
        cout << "10. Sort Projects\n";
        cout << "11. Add Entity\n";
        cout << "12. Add Trade Link\n";
        cout << "13. Best Trade Route (Dijkstra)\n";
        cout << "14. Portfolio Builder\n";
        cout << "0. Exit\n";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addCompany(); break;
            case 2: searchCompany(); break;
            case 3: performTrade(); break;
            case 4: undoTrade(); break;
            case 5: addOrder(); break;
            case 6: processOrder(); break;
            case 7: addCertificate(); break;
            case 8: verifyCertificate(); break;
            case 9: addProject(); break;
            case 10: sortProjects(); break;
            case 11: addEntity(); break;
            case 12: addTradeLink(); break;
            case 13: bestTradeRoute(); break;
            case 14: portfolioBuilder(); break;
            case 0: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while(choice != 0);

    return 0;
}
