
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstring>
#include <iomanip>
#include <ctime>
#include <fstream>
#include <string>

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

using namespace std;


const int MAX_PORTS = 200;
const int MAX_ROUTES = 500;
const int MAX_COMPANIES = 50;
const int MAX_NAME_LEN = 50;
const int MAX_DATE_LEN = 11;
const int MAX_TIME_LEN = 6;


class RouteNode;
class Graph;
class NavigationSystem;

int stringToInt(const char* str) {
    int result = 0;
    int i = 0;
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result;
}

void copyString(char* dest, const char* src, int maxLen) {
    int i = 0;
    while (src[i] && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool stringsEqual(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] && s2[i]) {
        if (s1[i] != s2[i]) return false;
        i++;
    }
    return s1[i] == s2[i];
}


struct Date {
    int day;
    int month;
    int year;

    Date() : day(0), month(0), year(0) {}

    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    void parse(const char* dateStr) {
        char d[3] = "00", m[3] = "00", y[5] = "0000";
        int i = 0, j = 0;


        j = 0;
        while (dateStr[i] && dateStr[i] != '/' && j < 2) {
            d[j++] = dateStr[i++];
        }
        d[j] = '\0';
        day = stringToInt(d);


        if (dateStr[i] == '/') i++;


        j = 0;
        while (dateStr[i] && dateStr[i] != '/' && j < 2) {
            m[j++] = dateStr[i++];
        }
        m[j] = '\0';
        month = stringToInt(m);


        if (dateStr[i] == '/') i++;


        j = 0;
        while (dateStr[i] && dateStr[i] != ' ' && dateStr[i] != '\t' && dateStr[i] != '\0' && j < 4) {
            y[j++] = dateStr[i++];
        }
        y[j] = '\0';
        year = stringToInt(y);
    }

    bool equals(const Date& other) const {
        return day == other.day && month == other.month && year == other.year;
    }

    bool isBefore(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    bool isBeforeOrEqual(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day <= other.day;
    }

    Date nextDay() const {
        Date next = *this;
        next.day++;


        int daysInMonth = 31;
        if (month == 2) daysInMonth = 28;
        else if (month == 4 || month == 6 || month == 9 || month == 11) daysInMonth = 30;

        if (next.day > daysInMonth) {
            next.day = 1;
            next.month++;
            if (next.month > 12) {
                next.month = 1;
                next.year++;
            }
        }
        return next;
    }

    void print() const {
        cout << setfill('0') << setw(2) << day << "/"
            << setw(2) << month << "/"
            << setw(4) << year;
    }
};


struct Time {
    int hour;
    int minute;

    Time() : hour(0), minute(0) {}

    Time(int h, int m) : hour(h), minute(m) {}

    void parse(const char* timeStr) {
        char h[3] = "00", m[3] = "00";
        int i = 0, j = 0;

        j = 0;
        while (timeStr[i] && timeStr[i] != ':' && j < 2) {
            h[j++] = timeStr[i++];
        }
        h[j] = '\0';
        hour = stringToInt(h);


        if (timeStr[i] == ':') i++;


        j = 0;
        while (timeStr[i] && timeStr[i] != ' ' && timeStr[i] != '\t' && timeStr[i] != '\0' && j < 2) {
            m[j++] = timeStr[i++];
        }
        m[j] = '\0';
        minute = stringToInt(m);
    }

    int toMinutes() const {
        return hour * 60 + minute;
    }

    void fromMinutes(int minutes) {
        hour = minutes / 60;
        minute = minutes % 60;
    }

    bool isBefore(const Time& other) const {
        return toMinutes() < other.toMinutes();
    }

    bool isBeforeOrEqual(const Time& other) const {
        return toMinutes() <= other.toMinutes();
    }

    void print() const {
        cout << setfill('0') << setw(2) << hour << ":"
            << setw(2) << minute;
    }
};


class RouteNode {
public:
    char origin[MAX_NAME_LEN];
    char destination[MAX_NAME_LEN];
    Date date;
    char company[MAX_NAME_LEN];
    Time departure;
    Time arrival;
    int cost;
    RouteNode* next;  // For linked list in port

    RouteNode() : cost(0), next(0) {
        origin[0] = '\0';
        destination[0] = '\0';
        company[0] = '\0';
    }

    int getDuration() const {
        int departMinutes = departure.toMinutes();
        int arriveMinutes = arrival.toMinutes();

        // If arrival is before departure, it means next day
        if (arriveMinutes < departMinutes) {
            arriveMinutes += 24 * 60; // Add 24 hours
        }

        return arriveMinutes - departMinutes;
    }

    bool arrivesBefore(const RouteNode* nextRoute) const {
        if (!nextRoute) return true;

        Date arrivalDate = getArrivalDate();

        if (arrivalDate.isBefore(nextRoute->date)) {
            return true;
        }
        if (arrivalDate.equals(nextRoute->date)) {

            return arrival.isBeforeOrEqual(nextRoute->departure);
        }
        return false;
    }


    Date getArrivalDate() const {
        Date arrivalDate = date;
        if (arrival.toMinutes() < departure.toMinutes()) {

            arrivalDate = date.nextDay();
        }
        return arrivalDate;
    }

    void print() const {
        cout << "\n  " << origin << " -> " << destination;
        cout << "\n  Date: "; date.print();
        cout << " | Depart: "; departure.print();
        cout << " | Arrive: "; arrival.print();
        cout << "\n  Company: " << company;
        cout << " | Cost: $" << cost;
        cout << " | Duration: " << getDuration() / 60 << "h " << getDuration() % 60 << "m";
    }
};

class PortNode {
public:
    char name[MAX_NAME_LEN];
    int dailyCharge;
    RouteNode* routes;


    struct DockingShip {
        char shipName[MAX_NAME_LEN];
        char company[MAX_NAME_LEN];
        DockingShip* next;

        DockingShip() : next(0) {
            shipName[0] = '\0';
            company[0] = '\0';
        }
    };

    DockingShip* queueFront;
    DockingShip* queueRear;
    int queueSize;

    PortNode* next;

    PortNode() : dailyCharge(0), routes(0), queueFront(0),
        queueRear(0), queueSize(0), next(0) {
        name[0] = '\0';
    }

    void addRoute(RouteNode* route) {
        if (!routes) {
            routes = route;
        }
        else {
            RouteNode* current = routes;
            while (current->next) {
                current = current->next;
            }
            current->next = route;
        }
    }

    void addToQueue(const char* shipName, const char* company) {
        DockingShip* newShip = new DockingShip();
        copyString(newShip->shipName, shipName, MAX_NAME_LEN);
        copyString(newShip->company, company, MAX_NAME_LEN);

        if (!queueFront) {
            queueFront = queueRear = newShip;
        }
        else {
            queueRear->next = newShip;
            queueRear = newShip;
        }
        queueSize++;
    }

    void removeFromQueue() {
        if (!queueFront) return;

        DockingShip* temp = queueFront;
        queueFront = queueFront->next;
        if (!queueFront) queueRear = 0;

        delete temp;
        queueSize--;
    }

    void printQueue() const {
        if (queueSize == 0) {
            cout << "\n  No ships waiting";
            return;
        }

        cout << "\n  Ships waiting (" << queueSize << "):";
        DockingShip* current = queueFront;
        int count = 1;
        while (current) {
            cout << "\n    " << count++ << ". " << current->shipName
                << " (" << current->company << ")";
            current = current->next;
        }
    }

    void print() const {
        cout << "\n  " << name << " (Daily: $" << dailyCharge << ")";
        printQueue();
    }

    ~PortNode() {

        RouteNode* route = routes;
        while (route) {
            RouteNode* next = route->next;
            delete route;
            route = next;
        }


        DockingShip* ship = queueFront;
        while (ship) {
            DockingShip* next = ship->next;
            delete ship;
            ship = next;
        }
    }
};


class MinHeap {
public:
    struct HeapNode {
        int portIndex;
        int distance;

        HeapNode() : portIndex(-1), distance(0) {}
        HeapNode(int idx, int dist) : portIndex(idx), distance(dist) {}
    };

    HeapNode heap[MAX_PORTS];
    int heapSize;
    int position[MAX_PORTS];

    void swapNodes(int i, int j) {
        HeapNode temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;

        position[heap[i].portIndex] = i;
        position[heap[j].portIndex] = j;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[parent].distance <= heap[index].distance) break;

            swapNodes(parent, index);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < heapSize && heap[left].distance < heap[smallest].distance)
                smallest = left;
            if (right < heapSize && heap[right].distance < heap[smallest].distance)
                smallest = right;

            if (smallest == index) break;

            swapNodes(index, smallest);
            index = smallest;
        }
    }

public:
    MinHeap() : heapSize(0) {
        for (int i = 0; i < MAX_PORTS; i++) {
            position[i] = -1;
        }
    }

    bool isEmpty() const { return heapSize == 0; }

    void insert(int portIndex, int distance) {
        heap[heapSize] = HeapNode(portIndex, distance);
        position[portIndex] = heapSize;
        heapSize++;
        heapifyUp(heapSize - 1);
    }

    HeapNode extractMin() {
        HeapNode root = heap[0];
        position[root.portIndex] = -1;

        heap[0] = heap[heapSize - 1];
        position[heap[0].portIndex] = 0;
        heapSize--;

        if (heapSize > 0) {
            heapifyDown(0);
        }

        return root;
    }

    void decreaseKey(int portIndex, int newDistance) {
        int pos = position[portIndex];
        if (pos == -1 || heap[pos].distance <= newDistance) return;

        heap[pos].distance = newDistance;
        heapifyUp(pos);
    }

    bool contains(int portIndex) const {
        return position[portIndex] != -1;
    }
};

class Graph {
private:
    PortNode* head;
    PortNode* tail;
    int portCount;

    // For Dijkstra's algorithm
    int distances[MAX_PORTS];
    int previous[MAX_PORTS];
    PortNode* portArray[MAX_PORTS];

    // Company list
    char companyNames[MAX_COMPANIES][MAX_NAME_LEN];
    int companyCount;

    int findPortIndex(PortNode* port) {
        for (int i = 0; i < portCount; i++) {
            if (portArray[i] == port) return i;
        }
        return -1;
    }

public:
    Graph() : head(0), tail(0), portCount(0), companyCount(0) {
        for (int i = 0; i < MAX_PORTS; i++) {
            distances[i] = 999999;
            previous[i] = -1;
            portArray[i] = 0;
        }
    }


    void addPort(const char* name, int charge) {
        PortNode* existing = findPort(name);
        if (existing) {
            existing->dailyCharge = charge;
            return;
        }

        PortNode* newPort = new PortNode();
        copyString(newPort->name, name, MAX_NAME_LEN);
        newPort->dailyCharge = charge;

        if (!head) {
            head = tail = newPort;
        }
        else {
            tail->next = newPort;
            tail = newPort;
        }

        if (portCount < MAX_PORTS) {
            portArray[portCount] = newPort;
            portCount++;
        }
    }

    PortNode* findPort(const char* name) {
        PortNode* current = head;
        while (current) {
            if (stringsEqual(current->name, name)) {
                return current;
            }
            current = current->next;
        }
        return 0;
    }


    void addRoute(const char* origin, const char* dest, const char* dateStr,
        const char* deptStr, const char* arrvStr, int cost, const char* company) {
        PortNode* originPort = findPort(origin);
        PortNode* destPort = findPort(dest);

        if (!originPort) {
            addPort(origin, 0);
            originPort = findPort(origin);
        }
        if (!destPort) {
            addPort(dest, 0);
            destPort = findPort(dest);
        }

        RouteNode* newRoute = new RouteNode();
        copyString(newRoute->origin, origin, MAX_NAME_LEN);
        copyString(newRoute->destination, dest, MAX_NAME_LEN);
        copyString(newRoute->company, company, MAX_NAME_LEN);

        newRoute->date.parse(dateStr);
        newRoute->departure.parse(deptStr);
        newRoute->arrival.parse(arrvStr);
        newRoute->cost = cost;

        originPort->addRoute(newRoute);


        addCompany(company);
    }

    void addCompany(const char* company) {
        for (int i = 0; i < companyCount; i++) {
            if (stringsEqual(companyNames[i], company)) {
                return;
            }
        }

        if (companyCount < MAX_COMPANIES) {
            copyString(companyNames[companyCount], company, MAX_NAME_LEN);
            companyCount++;
        }
    }

    int getCompanyIndex(const char* company) {
        for (int i = 0; i < companyCount; i++) {
            if (stringsEqual(companyNames[i], company)) {
                return i;
            }
        }
        return -1;
    }

    const char* getCompanyName(int index) {
        if (index >= 0 && index < companyCount) {
            return companyNames[index];
        }
        return "Unknown";
    }

    void displayAllPorts() {
        cout << "\n\n=== PORTS ===";
        if (!head) {
            cout << "\nNo ports.";
            return;
        }

        PortNode* current = head;
        int count = 1;
        while (current) {
            cout << "\n" << count++ << ". " << current->name
                << " ($" << current->dailyCharge << "/day)";
            current = current->next;
        }
    }

    void displayAllCompanies() {
        cout << "\n\n=== COMPANIES ===";
        if (companyCount == 0) {
            cout << "\nNo companies.";
            return;
        }

        for (int i = 0; i < companyCount; i++) {
            cout << "\n" << i + 1 << ". " << companyNames[i];
        }
    }

    void displayRoutesFromPort(const char* portName) {
        PortNode* port = findPort(portName);
        if (!port) {
            cout << "\nPort not found!";
            return;
        }

        cout << "\n\n---ROUTES FROM " << portName << "---";
        RouteNode* route = port->routes;
        int count = 0;

        while (route) {
            count++;
            route->print();
            route = route->next;
        }

        if (count == 0) {
            cout << "\nNo routes.";
        }
    }

    void displayPortQueues() {
        cout << "\n\n---DOCKING QUEUES ---";
        PortNode* current = head;
        int count = 0;

        while (current) {
            if (current->queueSize > 0) {
                count++;
                current->print();
            }
            current = current->next;
        }

        if (count == 0) {
            cout << "\nNo ships waiting.";
        }
    }

    RouteNode** findDirectRoutes(const char* origin, const char* dest,
        const Date& date, int& count) {
        static RouteNode* results[MAX_ROUTES];
        count = 0;

        PortNode* originPort = findPort(origin);
        if (!originPort) return results;

        RouteNode* route = originPort->routes;
        while (route && count < MAX_ROUTES) {
            if (stringsEqual(route->destination, dest) &&
                route->date.equals(date)) {
                results[count++] = route;
            }
            route = route->next;
        }

        return results;
    }

    class UserPreferences {
    public:
        int preferredCompanyIndex;
        char avoidPort[MAX_NAME_LEN];
        int maxVoyageHours;

        UserPreferences() : preferredCompanyIndex(-1), maxVoyageHours(0) {
            avoidPort[0] = '\0';
        }

        bool isRouteAcceptable(RouteNode* route, Graph* graph) {

            if (preferredCompanyIndex >= 0) {
                int routeCompanyIndex = graph->getCompanyIndex(route->company);
                if (routeCompanyIndex != preferredCompanyIndex) return false;
            }


            if (avoidPort[0] != '\0') {
                if (stringsEqual(route->origin, avoidPort) ||
                    stringsEqual(route->destination, avoidPort)) {
                    return false;
                }
            }


            if (maxVoyageHours > 0) {
                int routeHours = route->getDuration() / 60;
                if (route->getDuration() % 60 > 0) routeHours++;
                if (routeHours > maxVoyageHours) return false;
            }

            return true;
        }
    };

    RouteNode** findCheapestPath(const char* origin, const char* dest,
        UserPreferences& prefs, int& pathLength) {
        static RouteNode* path[MAX_ROUTES];
        pathLength = 0;

        for (int i = 0; i < portCount; i++) {
            distances[i] = 999999;
            previous[i] = -1;
        }


        int startIndex = -1, endIndex = -1;
        for (int i = 0; i < portCount; i++) {
            if (stringsEqual(portArray[i]->name, origin)) startIndex = i;
            if (stringsEqual(portArray[i]->name, dest)) endIndex = i;
        }

        if (startIndex == -1 || endIndex == -1) return path;


        distances[startIndex] = 0;
        MinHeap heap;
        heap.insert(startIndex, 0);


        while (!heap.isEmpty()) {
            MinHeap::HeapNode node = heap.extractMin();
            int currentIndex = node.portIndex;

            if (currentIndex == endIndex) break;

            PortNode* currentPort = portArray[currentIndex];
            RouteNode* route = currentPort->routes;

            while (route) {

                if (!prefs.isRouteAcceptable(route, this)) {
                    route = route->next;
                    continue;
                }


                int destIndex = -1;
                for (int i = 0; i < portCount; i++) {
                    if (stringsEqual(portArray[i]->name, route->destination)) {
                        destIndex = i;
                        break;
                    }
                }

                if (destIndex == -1) {
                    route = route->next;
                    continue;
                }

                int newDist = distances[currentIndex] + route->cost;

                if (newDist < distances[destIndex]) {
                    distances[destIndex] = newDist;
                    previous[destIndex] = currentIndex;

                    if (heap.contains(destIndex)) {
                        heap.decreaseKey(destIndex, newDist);
                    }
                    else {
                        heap.insert(destIndex, newDist);
                    }
                }

                route = route->next;
            }
        }


        if (distances[endIndex] == 999999) return path;


        int reversePath[MAX_ROUTES];
        int revCount = 0;
        int current = endIndex;

        while (current != -1) {
            reversePath[revCount++] = current;
            current = previous[current];
        }


        for (int i = revCount - 1; i > 0; i--) {
            int fromIndex = reversePath[i];
            int toIndex = reversePath[i - 1];

            PortNode* fromPort = portArray[fromIndex];
            RouteNode* bestRoute = 0;
            int bestCost = 999999;


            RouteNode* route = fromPort->routes;
            while (route) {
                if (stringsEqual(route->destination, portArray[toIndex]->name) &&
                    prefs.isRouteAcceptable(route, this)) {
                    if (route->cost < bestCost) {
                        bestCost = route->cost;
                        bestRoute = route;
                    }
                }
                route = route->next;
            }

            if (bestRoute) {
                path[pathLength++] = bestRoute;
            }
        }

        return path;
    }

    RouteNode** findFastestPath(const char* origin, const char* dest,
        UserPreferences& prefs, int& pathLength) {
        static RouteNode* path[MAX_ROUTES];
        pathLength = 0;

        for (int i = 0; i < portCount; i++) {
            distances[i] = 999999;
            previous[i] = -1;
        }


        int startIndex = -1, endIndex = -1;
        for (int i = 0; i < portCount; i++) {
            if (stringsEqual(portArray[i]->name, origin)) startIndex = i;
            if (stringsEqual(portArray[i]->name, dest)) endIndex = i;
        }

        if (startIndex == -1 || endIndex == -1) return path;


        distances[startIndex] = 0;
        MinHeap heap;
        heap.insert(startIndex, 0);

        while (!heap.isEmpty()) {
            MinHeap::HeapNode node = heap.extractMin();
            int currentIndex = node.portIndex;

            if (currentIndex == endIndex) break;

            PortNode* currentPort = portArray[currentIndex];
            RouteNode* route = currentPort->routes;

            while (route) {

                if (!prefs.isRouteAcceptable(route, this)) {
                    route = route->next;
                    continue;
                }


                int destIndex = -1;
                for (int i = 0; i < portCount; i++) {
                    if (stringsEqual(portArray[i]->name, route->destination)) {
                        destIndex = i;
                        break;
                    }
                }

                if (destIndex == -1) {
                    route = route->next;
                    continue;
                }

                int newTime = distances[currentIndex] + route->getDuration();


                if (distances[currentIndex] > 0) {
                    newTime += 120;
                }

                if (newTime < distances[destIndex]) {
                    distances[destIndex] = newTime;
                    previous[destIndex] = currentIndex;

                    if (heap.contains(destIndex)) {
                        heap.decreaseKey(destIndex, newTime);
                    }
                    else {
                        heap.insert(destIndex, newTime);
                    }
                }

                route = route->next;
            }
        }


        if (distances[endIndex] == 999999) return path;


        int reversePath[MAX_ROUTES];
        int revCount = 0;
        int current = endIndex;

        while (current != -1) {
            reversePath[revCount++] = current;
            current = previous[current];
        }


        for (int i = revCount - 1; i > 0; i--) {
            int fromIndex = reversePath[i];
            int toIndex = reversePath[i - 1];

            PortNode* fromPort = portArray[fromIndex];
            RouteNode* bestRoute = 0;
            int bestTime = 999999;


            RouteNode* route = fromPort->routes;
            while (route) {
                if (stringsEqual(route->destination, portArray[toIndex]->name) &&
                    prefs.isRouteAcceptable(route, this)) {
                    int routeTime = route->getDuration();
                    if (routeTime < bestTime) {
                        bestTime = routeTime;
                        bestRoute = route;
                    }
                }
                route = route->next;
            }

            if (bestRoute) {
                path[pathLength++] = bestRoute;
            }
        }

        return path;
    }


    struct ConnectionPath {
        RouteNode* routes[5];
        int legCount;
        int totalCost;
        int totalTime;

        ConnectionPath() : legCount(0), totalCost(0), totalTime(0) {
            for (int i = 0; i < 5; i++) routes[i] = 0;
        }
    };

    void findAllValidConnections(const char* origin, const char* dest,
        const Date& searchDate, UserPreferences& prefs,
        ConnectionPath* results, int& resultCount,
        int maxLegs = 3) {
        resultCount = 0;

        PortNode* originPort = findPort(origin);
        PortNode* destPort = findPort(dest);

        if (!originPort || !destPort) return;


        struct SearchState {
            PortNode* currentPort;
            RouteNode* path[5];
            int legCount;
            Date arrivalDate;
            Time arrivalTime;
            int totalCost;

            SearchState() : currentPort(0), legCount(0), totalCost(0) {
                for (int i = 0; i < 5; i++) path[i] = 0;
            }
        };

        SearchState stack[MAX_ROUTES];
        int stackTop = -1;


        SearchState startState;
        startState.currentPort = originPort;
        startState.legCount = 0;
        startState.arrivalDate = searchDate;
        startState.arrivalTime = Time(0, 0);
        startState.totalCost = 0;
        for (int i = 0; i < 5; i++) startState.path[i] = 0;
        stack[++stackTop] = startState;

        while (stackTop >= 0 && resultCount < MAX_ROUTES) {
            SearchState current = stack[stackTop--];


            if (current.currentPort == destPort && current.legCount > 0) {

                ConnectionPath path;
                path.legCount = current.legCount;
                path.totalCost = current.totalCost;
                path.totalTime = 0;

                for (int i = 0; i < current.legCount && i < 5; i++) {
                    path.routes[i] = current.path[i];
                    path.totalTime += current.path[i]->getDuration();
                    if (i < current.legCount - 1) {
                        path.totalTime += 120;
                    }
                }

                results[resultCount++] = path;
                continue;
            }


            if (current.legCount >= maxLegs) continue;


            RouteNode* route = current.currentPort->routes;
            while (route) {
                if (prefs.isRouteAcceptable(route, this)) {
                    bool validDeparture = false;

                    if (current.legCount == 0) {

                        if (route->date.isBefore(searchDate)) {
                            route = route->next;
                            continue;
                        }
                        validDeparture = true;
                    }
                    else {

                        Date minDepartDate = current.arrivalDate;
                        Time minDepartTime = current.arrivalTime;


                        minDepartTime.fromMinutes(minDepartTime.toMinutes() + 120);
                        if (minDepartTime.toMinutes() >= 24 * 60) {
                            minDepartTime.fromMinutes(minDepartTime.toMinutes() - 24 * 60);
                            minDepartDate = minDepartDate.nextDay();
                        }

                        if (route->date.isBefore(minDepartDate)) {
                            route = route->next;
                            continue;
                        }
                        if (route->date.equals(minDepartDate) &&
                            route->departure.isBefore(minDepartTime)) {
                            route = route->next;
                            continue;
                        }
                        validDeparture = true;
                    }

                    if (validDeparture) {

                        SearchState nextState;
                        nextState.currentPort = findPort(route->destination);
                        nextState.legCount = current.legCount + 1;
                        nextState.arrivalDate = route->getArrivalDate();
                        nextState.arrivalTime = route->arrival;
                        nextState.totalCost = current.totalCost + route->cost;

                        // Copy path safely
                        for (int i = 0; i < current.legCount && i < 5; i++) {
                            nextState.path[i] = current.path[i];
                        }
                        if (current.legCount < 5) {
                            nextState.path[current.legCount] = route;
                        }

                        if (stackTop < MAX_ROUTES - 1) {
                            stack[++stackTop] = nextState;
                        }
                    }
                }
                route = route->next;
            }
        }
    }

    bool loadPortCharges(const char* filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "\nCannot open file: " << filename;
            return false;
        }

        string line;
        int count = 0;

        while (getline(file, line)) {

            if (line.empty()) continue;

            char portName[MAX_NAME_LEN] = { 0 };
            char chargeStr[20] = { 0 };

            int i = 0, j = 0;
            int len = static_cast<int>(line.length());

            while (i < len && line[i] != ' ' && line[i] != '\t' && j < MAX_NAME_LEN - 1) {
                portName[j++] = line[i++];
            }
            portName[j] = '\0';


            while (i < len && (line[i] == ' ' || line[i] == '\t')) i++;


            j = 0;
            while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n' && j < 19) {
                chargeStr[j++] = line[i++];
            }
            chargeStr[j] = '\0';

            int charge = stringToInt(chargeStr);

            if (portName[0] != '\0' && charge > 0) {
                addPort(portName, charge);
                count++;
            }
        }

        file.close();
        cout << "\nLoaded " << count << " ports from " << filename;
        return true;
    }

    bool loadRoutes(const char* filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "\nCannot open file: " << filename;
            return false;
        }

        string line;
        int count = 0;

        while (getline(file, line)) {

            if (line.empty()) continue;

            char origin[MAX_NAME_LEN] = { 0 };
            char dest[MAX_NAME_LEN] = { 0 };
            char dateStr[MAX_DATE_LEN] = { 0 };
            char deptStr[MAX_TIME_LEN] = { 0 };
            char arrvStr[MAX_TIME_LEN] = { 0 };
            char costStr[20] = { 0 };
            char company[MAX_NAME_LEN] = { 0 };

            int field = 0;
            int i = 0, j = 0;
            int len = static_cast<int>(line.length());


            while (i < len) {
                while (i < len && (line[i] == ' ' || line[i] == '\t')) i++;

                if (i >= len) break;


                j = 0;
                while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
                    switch (field) {
                    case 0: if (j < MAX_NAME_LEN - 1) origin[j++] = line[i]; break;
                    case 1: if (j < MAX_NAME_LEN - 1) dest[j++] = line[i]; break;
                    case 2: if (j < MAX_DATE_LEN - 1) dateStr[j++] = line[i]; break;
                    case 3: if (j < MAX_TIME_LEN - 1) deptStr[j++] = line[i]; break;
                    case 4: if (j < MAX_TIME_LEN - 1) arrvStr[j++] = line[i]; break;
                    case 5: if (j < 19) costStr[j++] = line[i]; break;
                    case 6: if (j < MAX_NAME_LEN - 1) company[j++] = line[i]; break;
                    }
                    i++;
                }

                switch (field) {
                case 0: origin[j] = '\0'; break;
                case 1: dest[j] = '\0'; break;
                case 2: dateStr[j] = '\0'; break;
                case 3: deptStr[j] = '\0'; break;
                case 4: arrvStr[j] = '\0'; break;
                case 5: costStr[j] = '\0'; break;
                case 6: company[j] = '\0'; break;
                }

                field++;
            }

            int cost = stringToInt(costStr);

            if (origin[0] != '\0' && dest[0] != '\0' && cost > 0) {
                addRoute(origin, dest, dateStr, deptStr, arrvStr, cost, company);
                count++;
            }
        }

        file.close();
        cout << "\nLoaded " << count << " routes from " << filename;
        return true;
    }


    void simulateDockingQueues() {
        cout << "\n\n---SIMULATING DOCKING QUEUES---";

        PortNode* current = head;
        while (current) {
            if (current->queueSize > 0) {
                cout << "\nProcessing queue at " << current->name << "...";
                current->removeFromQueue();
                cout << "\n  One ship processed. " << current->queueSize << " remaining.";
            }
            current = current->next;
        }
    }


    void generateCompanySubgraph(int companyIndex) {
        if (companyIndex < 0 || companyIndex >= companyCount) {
            cout << "\nInvalid company index!";
            return;
        }

        cout << "\n\n---- SUBGRAPH FOR " << companyNames[companyIndex] << "----";

        int routeCount = 0;
        PortNode* current = head;

        while (current) {
            RouteNode* route = current->routes;
            bool portHasRoutes = false;

            while (route) {
                if (getCompanyIndex(route->company) == companyIndex) {
                    if (!portHasRoutes) {
                        cout << "\n\nPort: " << current->name;
                        portHasRoutes = true;
                    }
                    route->print();
                    routeCount++;
                }
                route = route->next;
            }
            current = current->next;
        }

        if (routeCount == 0) {
            cout << "\nNo routes found.";
        }
        else {
            cout << "\n\nTotal routes: " << routeCount;
        }
    }


    int getPortCount() const { return portCount; }
    int getCompanyCount() const { return companyCount; }
    PortNode* getPortByIndex(int index) {
        if (index >= 0 && index < portCount) return portArray[index];
        return 0;
    }

    ~Graph() {
        PortNode* current = head;
        while (current) {
            PortNode* next = current->next;
            delete current;
            current = next;
        }
    }
};


class GraphicsManager {
private:
    sf::RenderWindow* window;
    Graph* graphRef;
    sf::Font font;
    bool windowOpen;


    enum ViewMode {
        MODE_IDLE,
        MODE_ALL_PORTS,
        MODE_PORT_ROUTES,
        MODE_BOOKED_ROUTE,
        MODE_CHEAPEST_PATH,
        MODE_FASTEST_PATH,
        MODE_MULTI_LEG,
        MODE_COMPANY_SUBGRAPH,
        MODE_COMPLETE_MAP
    };

    ViewMode currentMode;
    char currentPort[50];
    RouteNode* bookedRoute;
    RouteNode** currentPath;
    int pathLength;
    int selectedCompanyIndex;


    struct PortCoord {
        char name[50];
        float x;
        float y;
    };

    PortCoord portCoords[15];

public:
    GraphicsManager() : window(0), graphRef(0), windowOpen(false),
        currentMode(MODE_IDLE), bookedRoute(0),
        currentPath(0), pathLength(0), selectedCompanyIndex(-1) {
        currentPort[0] = '\0';
        initializePortCoordinates();
    }

    ~GraphicsManager() {
        if (window) {
            window->close();
            delete window;
        }
    }

    void initializePortCoordinates() {

        const char* testPorts[15] = {
            "Karachi", "Montreal", "Dubai", "Jeddah", "Oslo",
            "Shanghai", "Singapore", "Tokyo", "Mumbai", "Colombo",
            "Melbourne", "HongKong", "Marseille", "Genoa", "Rotterdam"
        };

        float centerX = 400.0f;
        float centerY = 300.0f;
        float radius = 250.0f;

        for (int i = 0; i < 15; i++) {
            copyString(portCoords[i].name, testPorts[i], 50);
            float angle = 2.0f * 3.14159f * static_cast<float>(i) / 15.0f;
            portCoords[i].x = centerX + radius * cos(angle);
            portCoords[i].y = centerY + radius * sin(angle);
        }
    }

    bool initialize(Graph* graph, int width = 800, int height = 600) {
        graphRef = graph;

        window = new sf::RenderWindow(sf::VideoMode(width, height),
            "OceanRoute Nav - Port Network");
        window->setFramerateLimit(60);

        // Try to load font
        if (!font.loadFromFile("arial.ttf")) {
            // Try Windows font
            if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
                // Use default if both fail
            }
        }

        windowOpen = true;
        return true;
    }

    void setGraph(Graph* graph) {
        graphRef = graph;
    }

    // State setters
    void showAllPorts() {
        currentMode = MODE_ALL_PORTS;
    }

    void showPortRoutes(const char* portName) {
        currentMode = MODE_PORT_ROUTES;
        copyString(currentPort, portName, 50);
    }

    void showBookedRoute(RouteNode* route) {
        currentMode = MODE_BOOKED_ROUTE;
        bookedRoute = route;
    }

    void showCheapestPath(RouteNode** path, int length) {
        currentMode = MODE_CHEAPEST_PATH;
        currentPath = path;
        pathLength = length;
    }

    void showFastestPath(RouteNode** path, int length) {
        currentMode = MODE_FASTEST_PATH;
        currentPath = path;
        pathLength = length;
    }

    void showMultiLegPath(RouteNode** path, int length) {
        currentMode = MODE_MULTI_LEG;
        currentPath = path;
        pathLength = length;
    }

    void showCompanySubgraph(int companyIndex) {
        currentMode = MODE_COMPANY_SUBGRAPH;
        selectedCompanyIndex = companyIndex;
    }

    void showCompleteMap() {
        currentMode = MODE_COMPLETE_MAP;
    }

    void render() {
        if (!windowOpen || !window) return;

        window->clear(sf::Color(135, 206, 235)); // Sky blue background

        switch (currentMode) {
        case MODE_IDLE:
            renderIdle();
            break;
        case MODE_ALL_PORTS:
        case MODE_COMPLETE_MAP:
            renderAllPorts();
            break;
        case MODE_PORT_ROUTES:
            renderPortRoutes();
            break;
        case MODE_BOOKED_ROUTE:
            renderBookedRoute();
            break;
        case MODE_CHEAPEST_PATH:
            renderCheapestPath();
            break;
        case MODE_FASTEST_PATH:
            renderFastestPath();
            break;
        case MODE_MULTI_LEG:
            renderMultiLeg();
            break;
        case MODE_COMPANY_SUBGRAPH:
            renderCompanySubgraph();
            break;
        }

        window->display();
    }

    bool handleEvents() {
        if (!windowOpen || !window) return false;

        sf::Event event;
        while (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window->close();
                windowOpen = false;
                return false;
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window->close();
                    windowOpen = false;
                    return false;
                }
            }
        }
        return true;
    }

    bool isOpen() const {
        return windowOpen && window && window->isOpen();
    }

    void close() {
        if (window) {
            window->close();
            windowOpen = false;
        }
    }

private:
    void renderIdle() {
        sf::Text text;
        text.setFont(font);
        text.setString("Select menu options 2 or 4-9 to visualize");
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::Black);
        text.setPosition(100.0f, 250.0f);
        if (window) window->draw(text);
    }

    void renderAllPorts() {
        if (!graphRef) return;

        // Draw all routes first
        for (int i = 0; i < 15; i++) {
            for (int j = i + 1; j < 15; j++) {
                // Check if route exists in graph
                PortNode* port1 = graphRef->findPort(portCoords[i].name);
                PortNode* port2 = graphRef->findPort(portCoords[j].name);

                if (port1 && port2) {
                    // Check if route exists from port1 to port2
                    RouteNode* route = port1->routes;
                    while (route) {
                        if (stringsEqual(route->destination, portCoords[j].name)) {
                            drawRouteWithArrow(portCoords[i].x, portCoords[i].y,
                                portCoords[j].x, portCoords[j].y,
                                sf::Color(100, 100, 100), false);
                            break;
                        }
                        route = route->next;
                    }
                }
            }
        }

        // Draw all ports
        for (int i = 0; i < 15; i++) {
            drawPort(portCoords[i].x, portCoords[i].y, portCoords[i].name,
                sf::Color(100, 149, 237)); // Light blue
        }
    }

    void renderPortRoutes() {
        renderAllPorts(); // Draw base map

        // Highlight selected port
        int selectedIndex = -1;
        for (int i = 0; i < 15; i++) {
            if (stringsEqual(portCoords[i].name, currentPort)) {
                selectedIndex = i;
                break;
            }
        }

        if (selectedIndex != -1) {
            // Highlight port
            drawPort(portCoords[selectedIndex].x, portCoords[selectedIndex].y,
                portCoords[selectedIndex].name, sf::Color::Red);

            // Highlight routes from this port
            PortNode* port = graphRef->findPort(currentPort);
            if (port) {
                RouteNode* route = port->routes;
                while (route) {
                    int destIndex = -1;
                    for (int i = 0; i < 15; i++) {
                        if (stringsEqual(portCoords[i].name, route->destination)) {
                            destIndex = i;
                            break;
                        }
                    }

                    if (destIndex != -1) {
                        drawRouteWithArrow(portCoords[selectedIndex].x, portCoords[selectedIndex].y,
                            portCoords[destIndex].x, portCoords[destIndex].y,
                            sf::Color::Red, true);
                    }
                    route = route->next;
                }
            }
        }
    }

    void renderBookedRoute() {
        renderAllPorts(); // Draw base map

        if (bookedRoute) {
            int originIndex = -1, destIndex = -1;

            for (int i = 0; i < 15; i++) {
                if (stringsEqual(portCoords[i].name, bookedRoute->origin)) {
                    originIndex = i;
                }
                if (stringsEqual(portCoords[i].name, bookedRoute->destination)) {
                    destIndex = i;
                }
            }

            if (originIndex != -1 && destIndex != -1) {

                drawRouteWithArrow(portCoords[originIndex].x, portCoords[originIndex].y,
                    portCoords[destIndex].x, portCoords[destIndex].y,
                    sf::Color::Green, true);


                drawPort(portCoords[originIndex].x, portCoords[originIndex].y,
                    portCoords[originIndex].name, sf::Color::Green);
                drawPort(portCoords[destIndex].x, portCoords[destIndex].y,
                    portCoords[destIndex].name, sf::Color::Green);
            }
        }
    }

    void renderCheapestPath() {
        renderAllPorts();

        if (currentPath && pathLength > 0) {
            for (int i = 0; i < pathLength; i++) {
                RouteNode* leg = currentPath[i];
                int originIndex = -1, destIndex = -1;

                for (int j = 0; j < 15; j++) {
                    if (stringsEqual(portCoords[j].name, leg->origin)) {
                        originIndex = j;
                    }
                    if (stringsEqual(portCoords[j].name, leg->destination)) {
                        destIndex = j;
                    }
                }

                if (originIndex != -1 && destIndex != -1) {

                    drawRouteWithArrow(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[destIndex].x, portCoords[destIndex].y,
                        sf::Color(255, 165, 0), true);


                    drawPort(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[originIndex].name, sf::Color(255, 165, 0));
                    if (i == pathLength - 1) { // Last leg, highlight destination too
                        drawPort(portCoords[destIndex].x, portCoords[destIndex].y,
                            portCoords[destIndex].name, sf::Color(255, 165, 0));
                    }
                }
            }
        }
    }

    void renderFastestPath() {
        renderAllPorts();

        if (currentPath && pathLength > 0) {
            for (int i = 0; i < pathLength; i++) {
                RouteNode* leg = currentPath[i];
                int originIndex = -1, destIndex = -1;

                for (int j = 0; j < 15; j++) {
                    if (stringsEqual(portCoords[j].name, leg->origin)) {
                        originIndex = j;
                    }
                    if (stringsEqual(portCoords[j].name, leg->destination)) {
                        destIndex = j;
                    }
                }

                if (originIndex != -1 && destIndex != -1) {

                    drawRouteWithArrow(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[destIndex].x, portCoords[destIndex].y,
                        sf::Color(128, 0, 128), true);


                    drawPort(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[originIndex].name, sf::Color(128, 0, 128));
                    if (i == pathLength - 1) {
                        drawPort(portCoords[destIndex].x, portCoords[destIndex].y,
                            portCoords[destIndex].name, sf::Color(128, 0, 128));
                    }
                }
            }
        }
    }

    void renderMultiLeg() {
        renderAllPorts();

        if (currentPath && pathLength > 0) {
            for (int i = 0; i < pathLength; i++) {
                RouteNode* leg = currentPath[i];
                int originIndex = -1, destIndex = -1;

                for (int j = 0; j < 15; j++) {
                    if (stringsEqual(portCoords[j].name, leg->origin)) {
                        originIndex = j;
                    }
                    if (stringsEqual(portCoords[j].name, leg->destination)) {
                        destIndex = j;
                    }
                }

                if (originIndex != -1 && destIndex != -1) {

                    drawRouteWithArrow(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[destIndex].x, portCoords[destIndex].y,
                        sf::Color(0, 0, 139), true);


                    drawPort(portCoords[originIndex].x, portCoords[originIndex].y,
                        portCoords[originIndex].name, sf::Color(0, 0, 139));
                    if (i == pathLength - 1) {
                        drawPort(portCoords[destIndex].x, portCoords[destIndex].y,
                            portCoords[destIndex].name, sf::Color(0, 0, 139));
                    }
                }
            }
        }
    }

    void renderCompanySubgraph() {
        if (!graphRef) return;


        for (int i = 0; i < 15; i++) {
            drawPort(portCoords[i].x, portCoords[i].y, portCoords[i].name,
                sf::Color(100, 149, 237));
        }

        if (selectedCompanyIndex >= 0) {
            const char* companyName = graphRef->getCompanyName(selectedCompanyIndex);


            for (int i = 0; i < 15; i++) {
                PortNode* port = graphRef->findPort(portCoords[i].name);
                if (port) {
                    RouteNode* route = port->routes;
                    while (route) {
                        if (graphRef->getCompanyIndex(route->company) == selectedCompanyIndex) {
                            int destIndex = -1;
                            for (int j = 0; j < 15; j++) {
                                if (stringsEqual(portCoords[j].name, route->destination)) {
                                    destIndex = j;
                                    break;
                                }
                            }

                            if (destIndex != -1) {
                                drawRouteWithArrow(portCoords[i].x, portCoords[i].y,
                                    portCoords[destIndex].x, portCoords[destIndex].y,
                                    sf::Color(139, 69, 19), true); // Brown
                            }
                        }
                        route = route->next;
                    }
                }
            }
        }
    }

    void drawPort(float x, float y, const char* name, sf::Color color) {
        if (!window) return;


        sf::CircleShape circle(15.0f);
        circle.setPosition(x - 15.0f, y - 15.0f);
        circle.setFillColor(color);
        circle.setOutlineColor(sf::Color::Black);
        circle.setOutlineThickness(2.0f);
        window->draw(circle);


        sf::Text text;
        text.setFont(font);
        text.setString(name);
        text.setCharacterSize(12);
        text.setFillColor(sf::Color::Black);
        text.setPosition(x - 30.0f, y + 20.0f);
        window->draw(text);
    }

    void drawRouteWithArrow(float x1, float y1, float x2, float y2, sf::Color color, bool thick) {
        if (!window) return;

        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(x1, y1)),
            sf::Vertex(sf::Vector2f(x2, y2))
        };

        line[0].color = color;
        line[1].color = color;

        float thickness = thick ? 3.0f : 1.0f;


        for (float i = -thickness / 2.0f; i <= thickness / 2.0f; i += 0.5f) {
            line[0].position = sf::Vector2f(x1 + i, y1 + i);
            line[1].position = sf::Vector2f(x2 + i, y2 + i);
            window->draw(line, 2, sf::Lines);
        }


        drawArrowHead(x1, y1, x2, y2, color);
    }

    void drawArrowHead(float x1, float y1, float x2, float y2, sf::Color color) {

        float arrowSize = 10.0f;
        float angle = atan2(y2 - y1, x2 - x1);


        sf::ConvexShape arrowHead;
        arrowHead.setPointCount(3);
        arrowHead.setPoint(0, sf::Vector2f(x2, y2));
        arrowHead.setPoint(1, sf::Vector2f(
            x2 - arrowSize * cos(angle - 0.3f),
            y2 - arrowSize * sin(angle - 0.3f)));
        arrowHead.setPoint(2, sf::Vector2f(
            x2 - arrowSize * cos(angle + 0.3f),
            y2 - arrowSize * sin(angle + 0.3f)));

        arrowHead.setFillColor(color);
        window->draw(arrowHead);
    }
};

class NavigationSystem {
private:
    Graph graph;
    GraphicsManager graphics;
    Graph::UserPreferences userPrefs;
    bool dataLoaded;
    bool graphicsInitialized;

    void displayMainMenu() {
        cout << endl << endl;
        cout << "\n     OCEAN NAVIGATION SYSTEM";
        cout << "\n-----------------------------------------";
        cout << "\n 1. Load Data Files";
        cout << "\n 2. Display All Ports";
        cout << "\n 3. Display All Shipping Companies";
        cout << "\n 4. Display Routes from a Port";
        cout << "\n 5. Search and Book Route";
        cout << "\n 6. Find Cheapest Route";
        cout << "\n 7. Find Fastest Route";
        cout << "\n 8. Multi-leg Route Generation";
        cout << "\n 9. Generate Subgraph by Company";
        cout << "\n10. Set User Preferences";
        cout << "\n11. Manage Docking Queues";
        cout << "\n 0. Exit";
        cout << "\n---------------------------------------------";
        cout << "\nEnter your choice: ";
    }

    void loadDataFiles() {
        cout << "\nLoading data files...";
        graph.loadPortCharges("PortCharges.txt");
        graph.loadRoutes("Routes.txt");
        dataLoaded = true;
        cout << "\nData loaded!";
    }

    void displayAllPorts() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        graph.displayAllPorts();


        if (graphicsInitialized) {
            graphics.showAllPorts();
        }
    }

    void displayAllCompanies() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        graph.displayAllCompanies();
    }

    void displayRoutesFromPort() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        char portName[MAX_NAME_LEN];
        cout << "\nEnter port name: ";
        cin >> portName;

        graph.displayRoutesFromPort(portName);


        if (graphicsInitialized) {
            graphics.showPortRoutes(portName);
        }
    }


    void searchAndBookRoute() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        char origin[MAX_NAME_LEN], dest[MAX_NAME_LEN], dateStr[MAX_DATE_LEN];

        cout << "\nEnter origin port: ";
        cin >> origin;
        cout << "Enter destination port: ";
        cin >> dest;
        cout << "Enter date (DD/MM/YYYY): ";
        cin >> dateStr;

        Date searchDate;
        searchDate.parse(dateStr);


        int directRouteCount = 0;
        RouteNode** directRoutes = graph.findDirectRoutes(origin, dest, searchDate, directRouteCount);


        Graph::ConnectionPath connectingPaths[100];
        int connectingCount = 0;
        graph.findAllValidConnections(origin, dest, searchDate, userPrefs,
            connectingPaths, connectingCount, 3);

        if (directRouteCount == 0 && connectingCount == 0) {
            cout << "\nNo routes found .";
            return;
        }


        int optionNumber = 1;


        if (directRouteCount > 0) {
            cout << "\n\n---DIRECT ROUTES---";
            for (int i = 0; i < directRouteCount; i++) {
                cout << "\n\nOPTION " << optionNumber++ << ": DIRECT ROUTE";
                directRoutes[i]->print();
            }
        }


        if (connectingCount > 0) {
            cout << "\n\n---CONNECTING ROUTEs---";
            for (int i = 0; i < connectingCount && i < 10; i++) { // Limit display to 10
                cout << "\n\nOPTION " << optionNumber++ << ": CONNECTING ROUTE";
                cout << "\nLegs: " << connectingPaths[i].legCount;
                cout << "\nTotal Cost: $" << connectingPaths[i].totalCost;
                cout << "\nTotal Time: " << connectingPaths[i].totalTime / 60 << "h "
                    << connectingPaths[i].totalTime % 60 << "m";

                for (int j = 0; j < connectingPaths[i].legCount; j++) {
                    cout << "\n  Leg " << j + 1 << ": ";
                    connectingPaths[i].routes[j]->print();
                }
            }

            if (connectingCount > 10) {
                cout << "\n... and " << (connectingCount - 10) << " more connecting routes.";
            }
        }

        cout << "\n\nSelect option (1-" << (optionNumber - 1) << ", 0 to cancel): ";
        int choice;
        cin >> choice;

        if (choice >= 1 && choice <= (optionNumber - 1)) {
            RouteNode* bookedRoute = 0;
            RouteNode* multiLegPath[5];
            int multiLegLength = 0;
            int totalCost = 0;
            int totalTime = 0;


            if (directRouteCount > 0 && choice <= directRouteCount) {

                int directIndex = choice - 1;
                bookedRoute = directRoutes[directIndex];
                cout << "\n\n--- BOOKED DIRECT ROUTE ---";
                bookedRoute->print();


                multiLegPath[0] = bookedRoute;
                multiLegLength = 1;
                totalCost = bookedRoute->cost;
                totalTime = bookedRoute->getDuration();
            }
            else {

                int connectingIndex = choice - directRouteCount - 1;
                if (connectingIndex >= 0 && connectingIndex < connectingCount) {
                    cout << "\n\n--- BOOKED CONNECTING ROUTE ---";
                    cout << "\nLegs: " << connectingPaths[connectingIndex].legCount;
                    cout << "\nTotal Cost: $" << connectingPaths[connectingIndex].totalCost;
                    cout << "\nTotal Time: " << connectingPaths[connectingIndex].totalTime / 60 << "h "
                        << connectingPaths[connectingIndex].totalTime % 60 << "m";


                    multiLegLength = connectingPaths[connectingIndex].legCount;
                    totalCost = connectingPaths[connectingIndex].totalCost;
                    totalTime = connectingPaths[connectingIndex].totalTime;

                    for (int i = 0; i < multiLegLength; i++) {
                        multiLegPath[i] = connectingPaths[connectingIndex].routes[i];
                        cout << "\n\nLeg " << i + 1 << ":";
                        multiLegPath[i]->print();
                    }
                }
            }

            cout << "\n\n--- BOOKING SUMMARY ---";
            cout << "\nTotal Cost: $" << totalCost;
            cout << "\nTotal Time: " << totalTime / 60 << "h " << totalTime % 60 << "m";
            cout << "\n\nBooking confirmed!";


            if (graphicsInitialized) {
                if (multiLegLength == 1) {

                    graphics.showBookedRoute(multiLegPath[0]);
                }
                else {

                    graphics.showMultiLegPath(multiLegPath, multiLegLength);
                }
            }
        }
        else {
            cout << "\nBooking cancelled.";
        }
    }

    void findCheapestRoute() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        char origin[MAX_NAME_LEN], dest[MAX_NAME_LEN];

        cout << "\nEnter origin port: ";
        cin >> origin;
        cout << "Enter destination port: ";
        cin >> dest;

        int pathLength = 0;
        RouteNode** path = graph.findCheapestPath(origin, dest, userPrefs, pathLength);

        if (pathLength == 0) {
            cout << "\nNo route found.";
            return;
        }

        cout << "\n\n--- CHEAPEST ROUTE ---";
        int totalCost = 0;
        int totalTime = 0;

        for (int i = 0; i < pathLength; i++) {
            cout << "\n\nLeg " << i + 1 << ":";
            path[i]->print();
            totalCost += path[i]->cost;
            totalTime += path[i]->getDuration();

            if (i < pathLength - 1) {
                totalTime += 120;
            }
        }

        cout << "\n\n--- SUMMARY ---";
        cout << "\nLegs: " << pathLength;
        cout << "\nCost: $" << totalCost;
        cout << "\nTime: " << totalTime / 60 << "h " << totalTime % 60 << "m";


        if (graphicsInitialized) {
            graphics.showCheapestPath(path, pathLength);
        }
    }

    void findFastestRoute() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        char origin[MAX_NAME_LEN], dest[MAX_NAME_LEN];

        cout << "\nEnter origin port: ";
        cin >> origin;
        cout << "Enter destination port: ";
        cin >> dest;

        int pathLength = 0;
        RouteNode** path = graph.findFastestPath(origin, dest, userPrefs, pathLength);

        if (pathLength == 0) {
            cout << "\nNo route found.";
            return;
        }

        cout << "\n\n--- FASTEST ROUTE ---";
        int totalCost = 0;
        int totalTime = 0;

        for (int i = 0; i < pathLength; i++) {
            cout << "\n\nLeg " << i + 1 << ":";
            path[i]->print();
            totalCost += path[i]->cost;
            totalTime += path[i]->getDuration();

            if (i < pathLength - 1) {
                totalTime += 120;
            }
        }

        cout << "\n\n--- SUMMARY ---";
        cout << "\nLegs: " << pathLength;
        cout << "\nCost: $" << totalCost;
        cout << "\nTime: " << totalTime / 60 << "h " << totalTime % 60 << "m";


        if (graphicsInitialized) {
            graphics.showFastestPath(path, pathLength);
        }
    }

    void multiLegRouteGeneration() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        cout << "\n---MULTI-LEG ROUTE GENERATOR---";
        cout << "\nEnter number of legs (2-5): ";
        int numLegs;
        cin >> numLegs;

        if (numLegs < 2 || numLegs > 5) {
            cout << "\nInvalid number of legs!";
            return;
        }

        char ports[6][MAX_NAME_LEN];
        char dateStr[MAX_DATE_LEN];

        cout << "\nEnter start port: ";
        cin >> ports[0];

        for (int i = 1; i <= numLegs; i++) {
            cout << "Enter destination for leg " << i << ": ";
            cin >> ports[i];
        }

        cout << "Enter start date (DD/MM/YYYY): ";
        cin >> dateStr;

        Date currentDate;
        currentDate.parse(dateStr);

        RouteNode* routePath[5];
        int pathLength = 0;
        bool validRoute = true;
        int totalCost = 0;
        int totalTime = 0;

        cout << "\n\n--- BUILDING MULTI-LEG ROUTE ----";

        for (int i = 0; i < numLegs && validRoute; i++) {
            cout << "\n\nLeg " << i + 1 << ": " << ports[i] << " -> " << ports[i + 1];


            PortNode* originPort = graph.findPort(ports[i]);
            PortNode* destPort = graph.findPort(ports[i + 1]);

            if (!originPort) {
                cout << "\n  ERROR: Port '" << ports[i] << "' not found!";
                validRoute = false;
                break;
            }

            if (!destPort) {
                cout << "\n  ERROR: Port '" << ports[i + 1] << "' not found!";
                validRoute = false;
                break;
            }

            RouteNode* bestRoute = 0;
            int bestCost = 999999;
            bool routeFound = false;


            RouteNode* route = originPort->routes;
            while (route) {

                if (stringsEqual(route->destination, ports[i + 1])) {

                    if (userPrefs.isRouteAcceptable(route, &graph)) {

                        if (route->date.isBeforeOrEqual(currentDate) ||
                            route->date.equals(currentDate)) {

                            if (route->cost < bestCost) {
                                bestCost = route->cost;
                                bestRoute = route;
                                routeFound = true;
                            }
                        }
                    }
                }
                route = route->next;
            }

            if (routeFound && bestRoute) {
                routePath[pathLength++] = bestRoute;
                totalCost += bestRoute->cost;
                totalTime += bestRoute->getDuration();


                if (i < numLegs - 1) {
                    totalTime += 120;
                }


                currentDate = bestRoute->getArrivalDate();


                Time arrivalTime = bestRoute->arrival;
                arrivalTime.fromMinutes(arrivalTime.toMinutes() + 120);
                if (arrivalTime.toMinutes() >= 24 * 60) {
                    arrivalTime.fromMinutes(arrivalTime.toMinutes() - 24 * 60);
                    currentDate = currentDate.nextDay();
                }

                cout << "\n  Route found!";
                bestRoute->print();
            }
            else {
                cout << "\n  ERROR: No acceptable route found for leg " << i + 1;
                validRoute = false;
                break;
            }
        }

        if (validRoute && pathLength == numLegs) {
            cout << "\n\n--- MULTI-LEG ROUTE COMPLETE ---";
            cout << "\nRoute: " << ports[0];
            for (int i = 1; i <= numLegs; i++) {
                cout << " -> " << ports[i];
            }

            for (int i = 0; i < pathLength; i++) {
                cout << "\n\nLeg " << i + 1 << ":";
                routePath[i]->print();
            }

            cout << "\n\n--- SUMMARY ---";
            cout << "\nTotal Legs: " << pathLength;
            cout << "\nTotal Cost: $" << totalCost;
            cout << "\nTotal Time: " << totalTime / 60 << "h " << totalTime % 60 << "m";


            if (graphicsInitialized) {
                graphics.showMultiLegPath(routePath, pathLength);
            }
        }
        else {
            cout << "\n\nFailed to build multi-leg route.";
        }
    }

    void generateSubgraph() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        graph.displayAllCompanies();
        cout << "\n\nEnter company number: ";
        int compNum;
        cin >> compNum;

        if (compNum >= 1 && compNum <= graph.getCompanyCount()) {
            graph.generateCompanySubgraph(compNum - 1);


            if (graphicsInitialized) {
                graphics.showCompanySubgraph(compNum - 1);
            }
        }
        else {
            cout << "\nInvalid!";
        }
    }

    void setUserPreferences() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        int choice;
        do {
            cout << "\n\n--- PREFERENCES ---";
            cout << "\n1. Set Preferred Company";
            cout << "\n2. Set Port to Avoid";
            cout << "\n3. Set Maximum Voyage Hours";
            cout << "\n4. View Current Preferences";
            cout << "\n5. Clear Preferences";
            cout << "\n6. Back to Main Menu";
            cout << "\nEnter choice: ";
            cin >> choice;

            switch (choice) {
            case 1: {
                graph.displayAllCompanies();
                cout << "\nEnter company number (0 for no preference): ";
                int compNum;
                cin >> compNum;
                if (compNum == 0) {
                    userPrefs.preferredCompanyIndex = -1;
                    cout << "\nCompany preference cleared!";
                }
                else if (compNum >= 1 && compNum <= graph.getCompanyCount()) {
                    userPrefs.preferredCompanyIndex = compNum - 1;
                    cout << "\nPreferred company set.";
                }
                else {
                    cout << "\nInvalid!";
                }
                break;
            }
            case 2: {
                char portName[MAX_NAME_LEN];
                cout << "\nEnter port name to avoid (or 'none' to clear): ";
                cin >> portName;
                if (stringsEqual(portName, "none")) {
                    userPrefs.avoidPort[0] = '\0';
                    cout << "\nPort avoidance cleared!";
                }
                else {
                    copyString(userPrefs.avoidPort, portName, MAX_NAME_LEN);
                    cout << "\nPort added to avoid list!";
                }
                break;
            }
            case 3: {
                cout << "\nEnter maximum voyage hours per leg (0 for no limit): ";
                cin >> userPrefs.maxVoyageHours;
                cout << "\nMaximum voyage hours set!";
                break;
            }
            case 4: {
                cout << "\n---CURRENT PREFERENCES----";
                if (userPrefs.preferredCompanyIndex >= 0) {
                    cout << "\nPreferred Company: "
                        << graph.getCompanyName(userPrefs.preferredCompanyIndex);
                }
                else {
                    cout << "\nPreferred Company: None";
                }
                if (userPrefs.avoidPort[0] != '\0') {
                    cout << "\nAvoid Port: " << userPrefs.avoidPort;
                }
                else {
                    cout << "\nAvoid Port: None";
                }
                if (userPrefs.maxVoyageHours > 0) {
                    cout << "\nMax Voyage Hours: " << userPrefs.maxVoyageHours;
                }
                else {
                    cout << "\nMax Voyage Hours: No limit";
                }
                break;
            }
            case 5: {
                userPrefs = Graph::UserPreferences();
                cout << "\nAll preferences cleared!";
                break;
            }
            }
        } while (choice != 6);
    }

    void manageDockingQueues() {
        if (!dataLoaded) {
            cout << "\nLoad data first!";
            return;
        }

        int choice;
        do {
            cout << "\n\n---DOCKING QUEUES----";
            cout << "\n1. View All Port Queues";
            cout << "\n2. Add Ship to Queue";
            cout << "\n3. Process Ships from Queues";
            cout << "\n4. Back to Main Menu";
            cout << "\nEnter choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                graph.displayPortQueues();
                break;
            case 2: {
                char portName[MAX_NAME_LEN], shipName[MAX_NAME_LEN], company[MAX_NAME_LEN];

                cout << "\nEnter port name: ";
                cin >> portName;
                cout << "Enter ship name: ";
                cin >> shipName;
                cout << "Enter company: ";
                cin >> company;

                PortNode* port = graph.findPort(portName);
                if (port) {
                    port->addToQueue(shipName, company);
                    cout << "\nShip added!";
                }
                else {
                    cout << "\nPort not found!";
                }
                break;
            }
            case 3:
                graph.simulateDockingQueues();
                break;
            }
        } while (choice != 4);
    }

    void displaySystemStatistics() {
        cout << "\n\n--- STATISTICS---";
        cout << "\nPorts: " << graph.getPortCount();
        cout << "\nCompanies: " << graph.getCompanyCount();
        cout << "\nData loaded: " << (dataLoaded ? "Yes" : "No");
    }

public:
    NavigationSystem() : dataLoaded(false), graphicsInitialized(false) {
        srand(static_cast<unsigned int>(time(0)));
    }

    void run() {
        cout << "\n   OCEAN ROUTE NAVIGATION SYSTEM"<<endl;

        if (graphics.initialize(&graph)) {
            graphics.setGraph(&graph);
            graphicsInitialized = true;
            cout << "\nGraphics window is initialized";
        }
        else {
            cout << "\nGraphics initialization failed";
        }

        int choice;
        do {

            if (graphicsInitialized && graphics.isOpen()) {
                graphics.handleEvents();
                graphics.render();
            }

            displayMainMenu();
            cin >> choice;

            switch (choice) {
            case 1:
                loadDataFiles();
                break;
            case 2:
                displayAllPorts();
                break;
            case 3:
                displayAllCompanies();
                break;
            case 4:
                displayRoutesFromPort();
                break;
            case 5:
                searchAndBookRoute();
                break;
            case 6:
                findCheapestRoute();
                break;
            case 7:
                findFastestRoute();
                break;
            case 8:
                multiLegRouteGeneration();
                break;
            case 9:
                generateSubgraph();
                break;
            case 10:
                setUserPreferences();
                break;
            case 11:
                manageDockingQueues();
                break;
            case 0:
                cout << "\n\nThank you for using the system!";

                if (graphicsInitialized) {
                    graphics.close();
                }
                break;
            default:
                cout << "\nInvalid choice!";
            }

        } while (choice != 0);
    }
};


int main() {
    NavigationSystem system;
    system.run();
    return 0;
}
