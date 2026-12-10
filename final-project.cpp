
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

//  FLIGHT STRUCTURE 

struct flight {
    int ID;
    string source;
    string destination;
    string airline;
    int departureHour;
    int departureMinute;
    int arrivalHour;
    int arrivalMinute;
    double duration;
    double price;
    string flightstatue;
    int delayMinutes;
    int priorityScore;
};

struct node {
    flight info;
    node* left;
    node* right;
};

// Forward declarations
class departureQueue;
class graph;


// MODULE 1:


class flightSyestem {
public:

    node* root;

    flightSyestem() {
        root = NULL;
    }

    node* AddFlight(node* root, flight newflight) {

        if (root == NULL) {
            node* newnode = new node;
            newnode->info = newflight;
            newnode->left = NULL;
            newnode->right = NULL;
            return newnode;
        }
        else if (newflight.ID < root->info.ID) {
            root->left = AddFlight(root->left, newflight);
        }
        else if (newflight.ID > root->info.ID) {
            root->right = AddFlight(root->right, newflight);
        }
        else {
            cout << "ID already exists" << endl;
        }

        return root;
    }

    node* searchFlight(node* root, int id) {

        if (root == NULL) {
            return NULL;
        }
        else if (id == root->info.ID) {
            return root;
        }
        else if (id < root->info.ID) {
            return searchFlight(root->left, id);
        }
        else {
            return searchFlight(root->right, id);
        }
    }

    node* findMin(node* root) {

        while (root->left != NULL) {
            root = root->left;
        }

        return root;
    }

    node* deleteNode(node* root, int id) {

        if (root == NULL) {
            return NULL;
        }

        if (id < root->info.ID) {
            root->left = deleteNode(root->left, id);
        }
        else if (id > root->info.ID) {
            root->right = deleteNode(root->right, id);
        }
        else {

            if (root->left == NULL && root->right == NULL) {
                delete root;
                return NULL;
            }
            else if (root->left == NULL) {
                node* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == NULL) {
                node* temp = root->left;
                delete root;
                return temp;
            }
            else {
                node* temp = findMin(root->right);
                root->info = temp->info;
                root->right = deleteNode(root->right, temp->info.ID);
            }
        }

        return root;
    }

    void inorder(node* root) {

        if (root == NULL) {
            return;
        }

        inorder(root->left);

        cout << "\nFlight ID: " << root->info.ID << endl;
        cout << "Source: " << root->info.source << endl;
        cout << "Destination: " << root->info.destination << endl;
        cout << "Airline: " << root->info.airline << endl;
        cout << "Departure: " << root->info.departureHour
            << ":" << root->info.departureMinute << endl;
        cout << "Arrival: " << root->info.arrivalHour
            << ":" << root->info.arrivalMinute << endl;
        cout << "Duration: " << root->info.duration << endl;
        cout << "Price: " << root->info.price << endl;
        cout << "Status: " << root->info.flightstatue << endl;

        inorder(root->right);
    }

    string minutesToTime(int totalMinutes) {

        totalMinutes = totalMinutes % 1440;

        int hours = totalMinutes / 60;
        int minutes = totalMinutes % 60;

        string result = "";

        if (hours < 10) {
            result += "0";
        }

        result += to_string(hours);
        result += ":";

        if (minutes < 10) {
            result += "0";
        }

        result += to_string(minutes);

        return result;
    }

    void calculateETA(node* root) {

        if (root == NULL) {
            return;
        }

        calculateETA(root->left);

        int departure =
            root->info.departureHour * 60 +
            root->info.departureMinute;

        int arrival =
            root->info.arrivalHour * 60 +
            root->info.arrivalMinute;

        if (arrival < departure) {
            arrival = arrival + 1440;
        }

        int duration = root->info.duration * 60;
        int eta = departure + duration;

        cout << "\nFlight ID: " << root->info.ID << endl;
        cout << "Expected arrival time: "
            << minutesToTime(eta) << endl;

        if (eta == arrival) {
            cout << "On time" << endl;
        }
        else if (eta < arrival) {
            cout << "Early" << endl;
        }
        else {
            cout << "Delayed" << endl;
        }

        calculateETA(root->right);
    }

    int searchByStatus(node* root, string status) {

        if (root == NULL) {
            return 0;
        }

        int count = 0;

        count += searchByStatus(root->left, status);

        if (root->info.flightstatue == status) {

            cout << "\nFlight ID: " << root->info.ID << endl;
            cout << "Source: " << root->info.source << endl;
            cout << "Destination: " << root->info.destination << endl;
            cout << "Status: " << root->info.flightstatue << endl;

            count++;
        }

        count += searchByStatus(root->right, status);

        return count;
    }

    void saveFlights(node* root, ofstream& file) {

        if (root == NULL) {
            return;
        }

        saveFlights(root->left, file);

        file << root->info.ID << ",";
        file << root->info.source << ",";
        file << root->info.destination << ",";
        file << root->info.airline << ",";
        file << root->info.departureHour << ",";
        file << root->info.departureMinute << ",";
        file << root->info.arrivalHour << ",";
        file << root->info.arrivalMinute << ",";
        file << root->info.duration << ",";
        file << root->info.price << ",";
        file << root->info.flightstatue << endl;

        saveFlights(root->right, file);
    }

    void loadFlights() {

        ifstream file("flights.txt");

        if (!file) {
            cout << "No saved flight file found" << endl;
            return;
        }

        flight f;

        while (file >> f.ID) {

            file.ignore();

            getline(file, f.source, ',');
            getline(file, f.destination, ',');
            getline(file, f.airline, ',');

            file >> f.departureHour;
            file.ignore();

            file >> f.departureMinute;
            file.ignore();

            file >> f.arrivalHour;
            file.ignore();

            file >> f.arrivalMinute;
            file.ignore();

            file >> f.duration;
            file.ignore();

            file >> f.price;
            file.ignore();

            getline(file, f.flightstatue);

            f.delayMinutes = 0;
            f.priorityScore = 0;

            if (searchFlight(root, f.ID) == NULL) {
                root = AddFlight(root, f);
            }
        }

        file.close();

        cout << "Flights loaded successfully" << endl;
    }

    void bstMenu(departureQueue& q, graph& g);
};


// MODULE 2: 

class departureQueue {
public:

    flight heap[100];
    int heapSize;

    departureQueue() {
        heapSize = 0;
    }

    int calculatePriority(flight& f) {

        if (f.flightstatue == "Scheduled" ||
            f.flightstatue == "scheduled") {

            f.delayMinutes = 0;
            f.priorityScore = 100;
        }
        else if (f.flightstatue == "Delayed" ||
            f.flightstatue == "delayed") {

            f.priorityScore = 200 + f.delayMinutes;
        }
        else if (f.flightstatue == "Emergency" ||
            f.flightstatue == "emergency") {

            f.priorityScore = 300 + f.delayMinutes;
        }

        return f.priorityScore;
    }

    bool higherPriority(flight a, flight b) {

        if (a.priorityScore != b.priorityScore) {
            return a.priorityScore > b.priorityScore;
        }

        int timeA =
            a.departureHour * 60 + a.departureMinute;

        int timeB =
            b.departureHour * 60 + b.departureMinute;

        if (timeA != timeB) {
            return timeA < timeB;
        }

        return a.ID < b.ID;
    }

    void heapifyUp(int i) {

        while (i > 0) {

            int parent = (i - 1) / 2;

            if (higherPriority(heap[i], heap[parent])) {

                flight temp = heap[i];
                heap[i] = heap[parent];
                heap[parent] = temp;

                i = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int i) {

        while (i < heapSize) {

            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int highest = i;

            if (left < heapSize &&
                higherPriority(heap[left], heap[highest])) {

                highest = left;
            }

            if (right < heapSize &&
                higherPriority(heap[right], heap[highest])) {

                highest = right;
            }

            if (highest == i) {
                return;
            }

            flight temp = heap[i];
            heap[i] = heap[highest];
            heap[highest] = temp;

            i = highest;
        }
    }

    int findFlight(int ID) {

        for (int i = 0; i < heapSize; i++) {

            if (heap[i].ID == ID) {
                return i;
            }
        }

        return -1;
    }

    void heapInsert(flight f) {

        if (heapSize >= 100) {
            cout << "Heap is full" << endl;
            return;
        }

        if (findFlight(f.ID) != -1) {
            cout << "ID already exists in departure queue" << endl;
            return;
        }

        if (f.flightstatue != "Scheduled" &&
            f.flightstatue != "scheduled" &&
            f.flightstatue != "Delayed" &&
            f.flightstatue != "delayed") {

            cout << "Flight cannot be registered" << endl;
            return;
        }

        if (f.delayMinutes < 0 || f.delayMinutes > 99) {
            cout << "Delay must be between 0 and 99 minutes" << endl;
            return;
        }

        calculatePriority(f);

        heap[heapSize] = f;
        heapifyUp(heapSize);
        heapSize++;

        cout << "Flight added to departure queue" << endl;
    }

    void viewNextFlight() {

        if (heapSize == 0) {
            cout << "Departure queue is empty" << endl;
            return;
        }

        cout << "\nID: " << heap[0].ID << endl;
        cout << "Source: " << heap[0].source << endl;
        cout << "Destination: " << heap[0].destination << endl;
        cout << "Airline: " << heap[0].airline << endl;
        cout << "Departure: " << heap[0].departureHour
            << ":" << heap[0].departureMinute << endl;
        cout << "Arrival: " << heap[0].arrivalHour
            << ":" << heap[0].arrivalMinute << endl;
        cout << "Status: " << heap[0].flightstatue << endl;
        cout << "Delay: " << heap[0].delayMinutes << " minutes" << endl;
        cout << "Priority score: " << heap[0].priorityScore << endl;
    }

    void clearFlight(int ID) {

        int index = findFlight(ID);

        if (index == -1) {
            cout << "Flight not found in departure queue" << endl;
            return;
        }

        heap[index] = heap[heapSize - 1];
        heapSize--;

        if (index < heapSize) {

            if (index > 0 &&
                higherPriority(heap[index], heap[(index - 1) / 2])) {

                heapifyUp(index);
            }
            else {
                heapifyDown(index);
            }
        }

        cout << "Flight cleared from departure queue" << endl;
    }

    void declareEmergency(int ID) {

        int i = findFlight(ID);

        if (i == -1) {
            cout << "Flight not found" << endl;
            return;
        }

        if (heap[i].flightstatue == "Emergency" ||
            heap[i].flightstatue == "emergency") {

            cout << "Flight is already an Emergency" << endl;
            return;
        }

        heap[i].flightstatue = "Emergency";

        calculatePriority(heap[i]);
        heapifyUp(i);

        cout << "Flight declared as Emergency" << endl;
    }

    void updateDelay(int ID, int delay) {

        if (delay < 0 || delay > 99) {
            cout << "Delay must be between 0 and 99 minutes" << endl;
            return;
        }

        int i = findFlight(ID);

        if (i == -1) {
            cout << "Flight not found in departure queue" << endl;
            return;
        }

        heap[i].delayMinutes = delay;

        if ((heap[i].flightstatue == "Scheduled" ||
            heap[i].flightstatue == "scheduled") && delay > 0) {

            heap[i].flightstatue = "Delayed";
        }

        calculatePriority(heap[i]);

        if (i > 0 &&
            higherPriority(heap[i], heap[(i - 1) / 2])) {

            heapifyUp(i);
        }
        else {
            heapifyDown(i);
        }

        cout << "Flight delay updated successfully" << endl;
    }

    void removeRoot() {

        if (heapSize == 0) {
            cout << "Heap is empty" << endl;
            return;
        }

        heap[0] = heap[heapSize - 1];
        heapSize--;

        if (heapSize > 0) {
            heapifyDown(0);
        }
    }

    void displayBoard() {

        if (heapSize == 0) {
            cout << "Departure queue is empty" << endl;
            return;
        }

        departureQueue temp;

        temp.heapSize = heapSize;

        for (int i = 0; i < heapSize; i++) {
            temp.heap[i] = heap[i];
        }

        cout << "\nDeparture Board - Priority Wise" << endl;

        while (temp.heapSize > 0) {

            cout << "\nFlight ID: " << temp.heap[0].ID << endl;
            cout << "Source: " << temp.heap[0].source << endl;
            cout << "Destination: " << temp.heap[0].destination << endl;
            cout << "Airline: " << temp.heap[0].airline << endl;
            cout << "Departure: " << temp.heap[0].departureHour
                << ":" << temp.heap[0].departureMinute << endl;
            cout << "Arrival: " << temp.heap[0].arrivalHour
                << ":" << temp.heap[0].arrivalMinute << endl;
            cout << "Status: " << temp.heap[0].flightstatue << endl;
            cout << "Delay: " << temp.heap[0].delayMinutes << " minutes" << endl;
            cout << "Priority score: " << temp.heap[0].priorityScore << endl;

            temp.removeRoot();
        }
    }

    void savePriorityFlights() {

        ofstream file("priority_flights.txt");

        if (!file) {
            cout << "File could not be opened" << endl;
            return;
        }

        for (int i = 0; i < heapSize; i++) {

            file << heap[i].ID << " "
                << heap[i].source << " "
                << heap[i].destination << " "
                << heap[i].airline << " "
                << heap[i].departureHour << " "
                << heap[i].departureMinute << " "
                << heap[i].arrivalHour << " "
                << heap[i].arrivalMinute << " "
                << heap[i].duration << " "
                << heap[i].price << " "
                << heap[i].flightstatue << " "
                << heap[i].delayMinutes << endl;
        }

        file.close();

        cout << "Departure flights saved successfully" << endl;
    }

    void loadPriorityFlights() {

        ifstream file("priority_flights.txt");

        if (!file) {
            cout << "No priority flight file found" << endl;
            return;
        }

        heapSize = 0;

        flight f;

        while (file >> f.ID >> f.source >> f.destination
            >> f.airline >> f.departureHour
            >> f.departureMinute >> f.arrivalHour
            >> f.arrivalMinute >> f.duration
            >> f.price >> f.flightstatue
            >> f.delayMinutes) {

            if (heapSize == 100) {
                cout << "Heap is full" << endl;
                break;
            }

            if (findFlight(f.ID) != -1) {
                continue;
            }

            if (f.flightstatue != "Scheduled" &&
                f.flightstatue != "scheduled" &&
                f.flightstatue != "Delayed" &&
                f.flightstatue != "delayed" &&
                f.flightstatue != "Emergency" &&
                f.flightstatue != "emergency") {

                continue;
            }

            if (f.delayMinutes < 0 || f.delayMinutes > 99) {
                continue;
            }

            calculatePriority(f);

            heap[heapSize] = f;
            heapifyUp(heapSize);
            heapSize++;
        }

        file.close();

        cout << "Priority flights loaded successfully" << endl;
    }

    void heapMenu(flightSyestem& bst, graph& g);
};


// MODULE 3: GRAPH

struct graphNode {
    flight info;
    int destination;
    graphNode* next;
};

class graph {
public:

    string airports[50];
    graphNode* list[50];
    int airportCount;

    graph() {
        airportCount = 0;

        for (int i = 0; i < 50; i++) {
            list[i] = NULL;
        }
    }

    void clearGraph() {

        for (int i = 0; i < airportCount; i++) {

            graphNode* location = list[i];

            while (location != NULL) {

                graphNode* temp = location;
                location = location->next;

                delete temp;
            }

            list[i] = NULL;
        }

        airportCount = 0;
    }

    int findAirport(string name) {

        for (int i = 0; i < airportCount; i++) {

            if (airports[i] == name) {
                return i;
            }
        }

        return -1;
    }

    int addAirport(string name) {

        int index = findAirport(name);

        if (index != -1) {
            return index;
        }

        if (airportCount >= 50) {
            cout << "Airport limit reached" << endl;
            return -1;
        }

        airports[airportCount] = name;
        list[airportCount] = NULL;

        airportCount++;

        return airportCount - 1;
    }

    void addEdge(flight f) {

        int source = addAirport(f.source);
        int destination = addAirport(f.destination);

        if (source == -1 || destination == -1) {
            return;
        }

        graphNode* location = list[source];

        while (location != NULL) {

            if (location->info.ID == f.ID) {
                return;
            }

            location = location->next;
        }

        graphNode* newnode = new graphNode;

        newnode->info = f;
        newnode->destination = destination;
        newnode->next = NULL;

        if (list[source] == NULL) {
            list[source] = newnode;
        }
        else {

            location = list[source];

            while (location->next != NULL) {
                location = location->next;
            }

            location->next = newnode;
        }
    }

    void buildGraph(departureQueue& q) {

        clearGraph();

        for (int i = 0; i < q.heapSize; i++) {

            addEdge(q.heap[i]);
        }
    }

    void displayGraph() {

        if (airportCount == 0) {
            cout << "No airport connections available" << endl;
            return;
        }

        cout << "\nAirport Connections" << endl;

        for (int i = 0; i < airportCount; i++) {

            cout << "\n" << airports[i] << " -> ";

            graphNode* location = list[i];

            if (location == NULL) {
                cout << "No flights";
            }

            while (location != NULL) {

                cout << airports[location->destination]
                    << " (Flight ID: "
                    << location->info.ID << ") ";

                location = location->next;
            }

            cout << endl;
        }
    }

    // BFS: finds the route with the fewest flight legs

    void findFewestLegRoute(string source, string destination) {

        int start = findAirport(source);
        int finish = findAirport(destination);

        if (start == -1 || finish == -1) {
            cout << "Airport not found" << endl;
            return;
        }

        if (start == finish) {
            cout << "Source and destination are the same" << endl;
            return;
        }

        bool visited[50] = { false };
        int parent[50];
        int parentFlight[50];

        for (int i = 0; i < 50; i++) {
            parent[i] = -1;
            parentFlight[i] = -1;
        }

        int queue[50];
        int front = 0;
        int rear = 0;

        queue[rear++] = start;
        visited[start] = true;

        while (front < rear) {

            int current = queue[front++];

            if (current == finish) {
                break;
            }

            graphNode* location = list[current];

            while (location != NULL) {

                int next = location->destination;

                if (!visited[next]) {

                    visited[next] = true;
                    parent[next] = current;
                    parentFlight[next] = location->info.ID;

                    queue[rear++] = next;
                }

                location = location->next;
            }
        }

        if (!visited[finish]) {
            cout << "No route found" << endl;
            return;
        }

        int path[50];
        int flightPath[50];
        int count = 0;

        int current = finish;

        while (current != start) {

            path[count] = current;
            flightPath[count] = parentFlight[current];

            count++;

            current = parent[current];
        }

        cout << "\nFewest-Leg Route:" << endl;
        cout << source;

        for (int i = count - 1; i >= 0; i--) {

            cout << " --[Flight ID: " << flightPath[i] << "]--> ";
            cout << airports[path[i]];
        }

        cout << "\nTotal flight legs: " << count << endl;
    }

    // DFS: displays all possible simple routes

    bool visitedDFS[50];
    int routeAirports[50];
    int routeFlights[50];
    int routeCount;
    int totalRoutes;
    double lowestFare;
    bool routeFound;

    void DFS(int current, int destination, int legs) {

        if (current == destination) {

            totalRoutes++;
            routeFound = true;

            double fare = 0;

            cout << "\nRoute " << totalRoutes << ": ";

            for (int i = 0; i <= legs; i++) {

                cout << airports[routeAirports[i]];

                if (i < legs) {
                    cout << " --[Flight ID: "
                        << routeFlights[i] << "]--> ";
                }
            }

            for (int i = 0; i < legs; i++) {

                int from = routeAirports[i];
                graphNode* location = list[from];

                while (location != NULL) {

                    if (location->info.ID == routeFlights[i]) {
                        fare += location->info.price;
                        break;
                    }

                    location = location->next;
                }
            }

            cout << "\nTotal fare: " << fare << endl;

            if (fare < lowestFare) {
                lowestFare = fare;
            }

            return;
        }

        graphNode* location = list[current];

        while (location != NULL) {

            int next = location->destination;

            if (!visitedDFS[next]) {

                visitedDFS[next] = true;

                routeAirports[legs + 1] = next;
                routeFlights[legs] = location->info.ID;

                DFS(next, destination, legs + 1);

                visitedDFS[next] = false;
            }

            location = location->next;
        }
    }

    void displayAllRoutes(string source, string destination) {

        int start = findAirport(source);
        int finish = findAirport(destination);

        if (start == -1 || finish == -1) {
            cout << "Airport not found" << endl;
            return;
        }

        if (start == finish) {
            cout << "Source and destination are the same" << endl;
            return;
        }

        for (int i = 0; i < 50; i++) {
            visitedDFS[i] = false;
        }

        routeCount = 0;
        totalRoutes = 0;
        lowestFare = 999999999;
        routeFound = false;

        routeAirports[0] = start;
        visitedDFS[start] = true;

        cout << "\nAll Possible Routes:" << endl;

        DFS(start, finish, 0);

        if (!routeFound) {
            cout << "No route found" << endl;
        }
        else {
            cout << "\nTotal routes found: " << totalRoutes << endl;
            cout << "Lowest fare: " << lowestFare << endl;
        }
    }

    void graphMenu(departureQueue& q); };


// MODULE 1 MENU

void flightSyestem::bstMenu(departureQueue& q, graph& g) {

    int choice;

    do {

        cout << "\n===== MODULE 1: BST FLIGHT DATABASE =====" << endl;
        cout << "1. Add Flight" << endl;
        cout << "2. Search Flight" << endl;
        cout << "3. Delete Flight" << endl;
        cout << "4. Display All Flights" << endl;
        cout << "5. Calculate ETA" << endl;
        cout << "6. Save Flights" << endl;
        cout << "7. Load Flights" << endl;
        cout << "8. Search By Status" << endl;
        cout << "0. Back to Main Menu" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {

            flight f;

            cout << "Enter flight ID: ";
            cin >> f.ID;

            if (searchFlight(root, f.ID) != NULL) {
                cout << "ID already exists" << endl;
                break;
            }

            cout << "Enter source airport: ";
            cin >> f.source;

            cout << "Enter destination airport: ";
            cin >> f.destination;

            cout << "Enter airline: ";
            cin >> f.airline;

            cout << "Enter departure hour: ";
            cin >> f.departureHour;

            cout << "Enter departure minute: ";
            cin >> f.departureMinute;

            cout << "Enter arrival hour: ";
            cin >> f.arrivalHour;

            cout << "Enter arrival minute: ";
            cin >> f.arrivalMinute;

            cout << "Enter duration in hours: ";
            cin >> f.duration;

            cout << "Enter ticket price: ";
            cin >> f.price;

            cout << "Enter status (Scheduled/Delayed): ";
            cin >> f.flightstatue;

            f.delayMinutes = 0;
            f.priorityScore = 0;

            root = AddFlight(root, f);

            g.buildGraph(q);
            break;
        }

        case 2: {

            int id;

            cout << "Enter flight ID to search: ";
            cin >> id;

            node* result = searchFlight(root, id);

            if (result == NULL) {
                cout << "Flight not found" << endl;
            }
            else {

                cout << "\nFlight found" << endl;
                cout << "ID: " << result->info.ID << endl;
                cout << "Source: " << result->info.source << endl;
                cout << "Destination: " << result->info.destination << endl;
                cout << "Airline: " << result->info.airline << endl;
                cout << "Departure: " << result->info.departureHour
                    << ":" << result->info.departureMinute << endl;
                cout << "Arrival: " << result->info.arrivalHour
                    << ":" << result->info.arrivalMinute << endl;
                cout << "Duration: " << result->info.duration << endl;
                cout << "Price: " << result->info.price << endl;
                cout << "Status: " << result->info.flightstatue << endl;
            }

            break;
        }

        case 3: {

            int id;

            cout << "Enter flight ID to delete: ";
            cin >> id;

            if (searchFlight(root, id) == NULL) {
                cout << "Flight not found" << endl;
            }
            else {

                root = deleteNode(root, id);

                // Remove it from the departure queue too.
                q.clearFlight(id);

                g.buildGraph(q);

                cout << "Flight deleted from database" << endl;
            }

            break;
        }

        case 4:

            if (root == NULL) {
                cout << "No flights available" << endl;
            }
            else {
                inorder(root);
            }

            break;

        case 5:

            if (root == NULL) {
                cout << "No flights available" << endl;
            }
            else {
                calculateETA(root);
            }

            break;

        case 6: {

            ofstream file("flights.txt");

            if (file) {
                saveFlights(root, file);
                file.close();

                cout << "Flights saved successfully" << endl;
            }
            else {
                cout << "Error opening file" << endl;
            }

            break;
        }

        case 7:

            loadFlights();
            g.buildGraph(q);

            break;

        case 8: {

            string status;

            cout << "Enter flight status: ";
            cin >> status;

            int count = searchByStatus(root, status);

            if (count == 0) {
                cout << "No matching flights found" << endl;
            }

            cout << "Flights found: " << count << endl;

            break;
        }

        case 0:
            cout << "Returning to main menu" << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);
}


// MODULE 2 MENU

void departureQueue::heapMenu(flightSyestem& bst, graph& g) {

    int choice;

    do {

        cout << "\n===== MODULE 2: DEPARTURE QUEUE =====" << endl;
        cout << "1. Add Flight to Departure Queue" << endl;
        cout << "2. View Next Flight" << endl;
        cout << "3. Clear Flight" << endl;
        cout << "4. Declare Emergency" << endl;
        cout << "5. Update Delay" << endl;
        cout << "6. Display Departure Board" << endl;
        cout << "7. Save Priority Flights" << endl;
        cout << "8. Load Priority Flights" << endl;
        cout << "0. Back to Main Menu" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {

            int id;

            cout << "Enter existing flight ID from BST: ";
            cin >> id;

            node* result = bst.searchFlight(bst.root, id);

            if (result == NULL) {
                cout << "Flight does not exist in BST" << endl;
                break;
            }

            flight f = result->info;

            cout << "Enter delay minutes (0-99): ";
            cin >> f.delayMinutes;

            heapInsert(f);
            g.buildGraph(*this);
            break;
        }

        case 2:

            viewNextFlight();
            break;

        case 3: {

            int id;

            cout << "Enter flight ID to clear: ";
            cin >> id;

            clearFlight(id);
            g.buildGraph(*this);
            break;
        }

        case 4: {

            int id;

            cout << "Enter flight ID for emergency: ";
            cin >> id;

            declareEmergency(id);

            break;
        }

        case 5: {

            int id, delay;

            cout << "Enter flight ID: ";
            cin >> id;

            cout << "Enter delay minutes: ";
            cin >> delay;

            updateDelay(id, delay);

            break;
        }

        case 6:

            displayBoard();
            break;

        case 7:

            savePriorityFlights();
            break;

        case 8:

            loadPriorityFlights();
            g.buildGraph(*this);
            break;

        case 0:
            cout << "Returning to main menu" << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);
}


// MODULE 3 MENU

void graph::graphMenu(departureQueue& q) {

    int choice;

    do {

        cout << "\n===== MODULE 3: FLIGHT ROUTE GRAPH =====" << endl;
        cout << "1. Display Airport Connections" << endl;
        cout << "2. Find Route with Fewest Legs (BFS)" << endl;
        cout << "3. Display All Routes and Lowest Fare (DFS)" << endl;
        cout << "0. Back to Main Menu" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:

            buildGraph(q);
            displayGraph();

            break;

        case 2: {

            string source, destination;

            cout << "Enter source airport: ";
            cin >> source;

            cout << "Enter destination airport: ";
            cin >> destination;

            buildGraph(q);
            findFewestLegRoute(source, destination);

            break;
        }

        case 3: {

            string source, destination;

            cout << "Enter source airport: ";
            cin >> source;

            cout << "Enter destination airport: ";
            cin >> destination;

            buildGraph(q);
            displayAllRoutes(source, destination);

            break;
        }

        case 0:
            cout << "Returning to main menu" << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);
}


// MAIN MENU


int main() {

    flightSyestem bst;
    departureQueue q;
    graph g;

    // Load saved data
    bst.loadFlights();
    q.loadPriorityFlights();

    // Create graph from BST flight records
    g.buildGraph(q);
    int choice;

    do {

        cout << "       FLIGHT MANAGEMENT SYSTEM" << endl;

        cout << "1. Module 1 - Flight Database (BST)" << endl;
        cout << "2. Module 2 - Departure Queue (Heap)" << endl;
        cout << "3. Module 3 - Flight Routes (Graph)" << endl;
        cout << "0. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:

            bst.bstMenu(q, g);
            break;

        case 2:

            q.heapMenu(bst, g);
            break;

        case 3:

            g.graphMenu(q);
            break;

        case 0:

            cout << "\nSaving data..." << endl;

            {
                ofstream file("flights.txt");

                if (file) {
                    bst.saveFlights(bst.root, file);
                    file.close();
                }
            }

            q.savePriorityFlights();

            cout << "Flight Management System ended" << endl;

            break;

        default:

            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);

    return 0;
}
