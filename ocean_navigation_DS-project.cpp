#include<iostream>
#include<cstring>
#include<iomanip>
#include<ctime>
#include<fstream>
#include<string>


using namespace std;

const int MaxPorts = 200;
const int MaxRoutes = 500;
const int MaxCompanies = 10;

int strngToint(const string& str)
{
    int result = 0;
    for (char c : str)
    {
        if (c >= '0' && c <= '9')
        {
            result = result * 10 + (c - '0');
        }
    }
    return result;
}

//function for date reading
struct Date
{
    int day;
    int month;
    int year;
    
    Date()
    {
        day = 0;
        month = 0;
        year = 0;
    }
    
    Date(int d, int m, int y)
    {
        day = d;
        month = m;
        year = y;
    }
    
    void parse(const string& dateStr)
    {
        string d = "00";
        string m = "00";
        string y = "0000";
        
        int i = 0;
        
        d.clear();
        while (i < dateStr.length() && dateStr[i] != '/')
        {
            d += dateStr[i++];
        }
        day = strngToint(d);
        
        if (i < dateStr.length() && dateStr[i] == '/')
        {
            i++;
        }
        
        m.clear();
        while (i < dateStr.length() && dateStr[i] != '/')
        {
            m += dateStr[i++];
        }
        month = strngToint(m);
        
        if (i < dateStr.length() && dateStr[i] == '/')
        {
            i++;
        }
        
        y.clear();
        while (i < dateStr.length() && dateStr[i] != ' ' && dateStr[i] != '\t')
        {
            y += dateStr[i++];
        }
        year = strngToint(y);
    }
    
    bool Eql(const Date& other) const
    {
        return day == other.day && month == other.month && year == other.year;
    }
    
    bool isBefore(const Date& other) const
    {
        if (year != other.year)
        {
            return year < other.year;
        }
        if (month != other.month)
        {
            return month < other.month;
        }
        return day < other.day;
    }
    
    bool IsBeforeOrEql(const Date& other) const
    {
        if (year != other.year)
        {
            return year < other.year;
        }
        if (month != other.month)
        {
            return month < other.month;
        }
        return day <= other.day;
    }
    
    Date nextDay() const
    {
        Date next = *this;
        next.day++;
        int daysInMonth = 31;
        if (month == 2)
        {
            daysInMonth = 28;
        }
        else if (month == 4 || month == 6 || month == 9 || month == 11)
        {
            daysInMonth = 30;
        }
        if (next.day > daysInMonth)
        {
            next.day = 1;
            next.month++;
            if (next.month > 12)
            {
                next.month = 1;
                next.year++;
            }
        }
        return next;
    }
    
    void print() const
    {
        cout<<setfill('0')<<setw(2)<<day<<"/"<<setw(2)<<month<<"/"<<setw(4)<<year;
    }
};


//for time reading
struct Time
{
    int hour;
    int minute;
    
    Time()
    {
        hour=0;
		minute = 0;
    }
    
    Time(int h, int m)
    {
        hour=h;
        minute=m;
    }
    
    void parse(const string& TimeStr)
    {
        string h = "00";
        string m = "00";
        int i = 0;
        
        h.clear();
        while (i < TimeStr.length() && TimeStr[i] != ':')
        {
            h += TimeStr[i++];
        }
        hour = strngToint(h);
        
        if (i < TimeStr.length() && TimeStr[i] == ':')
        {
            i++;
        }
        
        m.clear();
        while (i < TimeStr.length() && TimeStr[i] != ' ' && TimeStr[i] != '\t')
        {
            m += TimeStr[i++];
        }
        minute = strngToint(m);
    }
    
    int toMin() const
    {
        return hour * 60 + minute;
    }
    
    void fromMin(int minutes)
    {
        hour = minutes / 60;
        minute = minutes % 60;
    }
    
    bool isBefore(const Time& other) 
    {
        return toMin() < other.toMin();
    }
    
    bool IsBeforeOrEql(const Time& other) 
    {
        return toMin() <= other.toMin();
    }
    
    void print() 
    {
        cout<<setfill('0')<<setw(2)<<hour<<":"<<setw(2)<<minute;
    }
};


//route node
class RouteNode
{
public:
    string origin;
    string destination;
    Date date;
    string company;
    Time departure;
    Time arrival;
    int cost;
    RouteNode* next;
    
    RouteNode()
    {
        cost = 0;
        next = nullptr;
    }
    
    int getDuration()
    {
        int departMin = departure.toMin();
        int arriveMin = arrival.toMin();
        
        if (arriveMin < departMin)
        {
            arriveMin += 24 * 60;
        }
        int diff = arriveMin - departMin;
        return diff;
    }
    
    bool arrivesBefore(RouteNode* nextRoute)
    {
        if (!nextRoute)
        {
            return true;
        }
        Date arrivalDate = GetArrDate();
        
        if (arrivalDate.isBefore(nextRoute->date))
        {
            return true;
        }
        if (arrivalDate.Eql(nextRoute->date))
        {
            return arrival.IsBeforeOrEql(nextRoute->departure);
        }
        return false;
    }
    
    Date GetArrDate()
    {
        Date arrivalDate = date;
        if (arrival.toMin() < departure.toMin())
        {
            arrivalDate = date.nextDay();
        }
        return arrivalDate;
    }
    
    void print()
    {
        cout<<endl<<"  "<<origin<<" -> "<<destination;
        cout<<endl<<"  Date: ";
        date.print();
        cout<<" | Depart: ";
        departure.print();
        cout<<" | Arrive: ";
        arrival.print();
        cout<<endl<<"  Company: "<<company;
        cout<<" | Cost: $"<<cost;
        int duration = getDuration();
        int h = duration / 60;
        int m = duration % 60;
        cout<<" | Duration: "<<h<<"h:"<<m<<"m";
    }
};



class SimpleMultiLegJourney
{
private:
    RouteNode* routes[10];
    int legCount;
    int totalCost;
    int totalTime;
    
public:
    SimpleMultiLegJourney()
    {
        legCount = 0;
        totalCost = 0;
        totalTime = 0;
        for (int i = 0; i < 10; i++)
        {
            routes[i] = 0;
        }
    }
    
    void clear()
    {
        for (int i = 0; i < legCount; i++)
        {
            routes[i] = 0;
        }
        legCount = 0;
        totalCost = 0;
        totalTime = 0;
    }
    
    bool addLeg(RouteNode* route)
    {
        if (legCount >= 10)
        {
            return false;
        }
        routes[legCount] = route;
        legCount++;
        totalCost += route->cost;
        totalTime += route->getDuration();
        if (legCount > 1)
        {
            totalTime += 120;
        }
        return true;
    }
    
    bool isValidJourney()
    {
        if (legCount < 2)
        {
            return true;
        }
        for (int i = 0; i < legCount - 1; i++)
        {
            if (!routes[i]->arrivesBefore(routes[i + 1]))
            {
                return false;
            }
        }
        return true;
    }
    
    void print()
    {
        cout<<endl<<endl;
        cout<<"--- MULTI-LEG JOURNEY ---"<<endl;
        cout<<"Total Legs: "<<legCount<<endl;
        cout<<"Total Cost: $"<<totalCost<<endl;
        cout<<"Total Time: "<<totalTime / 60<<"h "<<totalTime % 60<<"m"<<endl;
        
        for (int i = 0; i < legCount; i++)
        {
            cout<<endl;
            cout<<"Leg "<<i + 1<<":";
            routes[i]->print();
            if (i < legCount - 1)
            {
                cout<<" Layover: 2 hours"<<endl;
            }
        }
        if (isValidJourney())
        {
            cout<<endl;
            cout<<"Journey is valid"<<endl;
        }
        else
        {
            cout<<endl;
            cout<<"This Journey has timing conflicts"<<endl;
        }
    }
};


//port  node
class PortNode
{
public:
    string name;
    int dailyCharge;
    RouteNode* routes;
    
    
    //structurefor docking ships
    struct DockingShip
    {
        string SName;
        string company;
        DockingShip* next;
        
        DockingShip()
        {
            next = nullptr;
        }
    };
    
    DockingShip* front;
    DockingShip* rear;
    int queueSize;
    PortNode* next;
    
    PortNode()
    {
        dailyCharge = 0;
        queueSize = 0;
        routes = nullptr;
        front = nullptr;
        rear = nullptr;
        next = nullptr;
    }
    
    void addRoute(RouteNode* route)
    {
        if (!routes)
        {
            routes = route;
        }
        else
        {
            RouteNode* curr = routes;
            while (curr->next)
            {
                curr = curr->next;
            }
            curr->next = route;
        }
    }
    
    void addToQ(string& SName, string& company)
    {
        DockingShip* newShip = new DockingShip();
        newShip->SName = SName;
        newShip->company = company;
        if (!front)
        {
            front = rear = newShip;
        }
        else
        {
            rear->next = newShip;
            rear = newShip;
        }
        queueSize++;
    }
    
    void RemoveFromQ()
    {
        if (!front)
        {
            return;
        }
        
        DockingShip* temp = front;
        front = front->next;
        if (!front)
        {
            rear = 0;
        }
        delete temp;
        queueSize--;
    }
    
    void PrintQ()
    {
        if (queueSize == 0)
        {
            cout<<endl<<"  No ships waiting";
            return;
        }
        cout<<endl;
        cout<<"Ships waiting("<<queueSize<<"):";
        DockingShip* curr = front;
        int count = 1;
        while (curr)
        {
            cout<<endl;
            cout<<"    "<<count++<<". "<<curr->SName<<" ("<<curr->company<<")";
            curr = curr->next;
        }
    }
    
    void print()
    {
        cout<<endl<<"  "<<name<<" (Daily: $"<<dailyCharge<<")";
        PrintQ();
    }
    
    ~PortNode()
    {
        RouteNode* route = routes;
        while (route)
        {
            RouteNode* next = route->next;
            delete route;
            route = next;
        }
        DockingShip* ship = front;
        while (ship)
        {
            DockingShip* next = ship->next;
            delete ship;
            ship = next;
        }
    }
};


//minheap for dijkstra
class MinHeap
{
public:
    struct HeapNode
    {
        int portIndx;
        int dist;
        
        HeapNode()
        {
            portIndx = -1;
            dist = 0;
        }
        
        HeapNode(int idx, int d)
        {
            portIndx = idx;
            dist = d;
        }
    };
    
    HeapNode heap[MaxPorts];
    int heapSize;
    int pos[MaxPorts];
    
    void swapNodes(int i, int j)
    {
        HeapNode temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
        pos[heap[i].portIndx] = i;
        pos[heap[j].portIndx] = j;
    }
    
    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[parent].dist <= heap[index].dist)
            {
                break;
            }
            swapNodes(parent, index);
            index = parent;
        }
    }
    
    void heapifyDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;
            if (left < heapSize && heap[left].dist < heap[smallest].dist)
            {
                smallest = left;
            }
            if (right < heapSize && heap[right].dist < heap[smallest].dist)
            {
                smallest = right;
            }
            if (smallest == index)
            {
                break;
            }
            swapNodes(index, smallest);
            index = smallest;
        }
    }
    

    MinHeap()
    {
        heapSize = 0;
        for (int i = 0; i < MaxPorts; i++)
        {
            pos[i] = -1;
        }
    }
    
    bool isEmpty() 
    {
        return heapSize == 0;
    }
    
    void insert(int portIndx, int dist)
    {
        heap[heapSize] = HeapNode(portIndx, dist);
        pos[portIndx] = heapSize;
        heapSize++;
        heapifyUp(heapSize - 1);
    }
    
    HeapNode extractMin()
    {
        HeapNode root = heap[0];
        pos[root.portIndx] = -1;
        heap[0] = heap[heapSize - 1];
        pos[heap[0].portIndx] = 0;
        heapSize--;
        if (heapSize > 0)
        {
            heapifyDown(0);
        }
        return root;
    }
    
    void decreaseKey(int portIndx, int newDistance)
    {
        int position = pos[portIndx];
        if (position == -1 || heap[position].dist <= newDistance)
        {
            return;
        }
        heap[position].dist = newDistance;
        heapifyUp(position);
    }
    
    bool contains(int portIndx)
    {
        return pos[portIndx] != -1;
    }
};

class Graph
{
private:
    PortNode* head;
    PortNode* tail;
    int portCount;
    int distances[MaxPorts];
    int prev[MaxPorts];
    PortNode* portArray[MaxPorts];
    string companyNames[MaxCompanies];
    int companyCount;
    
    int findPortIndex(PortNode* port)
    {
        for (int i = 0; i < portCount; i++)
        {
            if (portArray[i] == port)
            {
                return i;
            }
        }
        return -1;
    }
    
public:
    Graph()
    {
        head = tail = nullptr;
        portCount = companyCount = 0;
        for (int i = 0; i < MaxPorts; i++)
        {
            distances[i] = 999999;
            prev[i] = -1;
            portArray[i] = 0;
        }
    }
    
    void addPort(string& name, int charge)
    {
        PortNode* existing = findPort(name);
        if (existing)
        {
            existing->dailyCharge = charge;
            return;
        }
        
        PortNode* newPort = new PortNode();
        newPort->name = name;
        newPort->dailyCharge = charge;
        
        if (!head)
        {
            head = tail = newPort;
        }
        else
        {
            tail->next = newPort;
            tail = newPort;
        }
        if (portCount < MaxPorts)
        {
            portArray[portCount] = newPort;
            portCount++;
        }
    }
    
    PortNode* findPort(const string& name)
    {
        PortNode* curr = head;
        while (curr)
        {
            if (curr->name == name)
            {
                return curr;
            }
            curr = curr->next;
        }
        return 0;
    }
    
    void addRoute(string& origin,string& dest, string& dateStr,string& deptStr,string& arrvStr, int cost, string& company)
    {
        PortNode* originPort = findPort(origin);
        PortNode* destPort = findPort(dest);
        if (!originPort)
        {
            addPort(origin, 0);
            originPort = findPort(origin);
        }
        if (!destPort)
        {
            addPort(dest, 0);
            destPort = findPort(dest);
        }
        
        RouteNode* newRoute = new RouteNode();
        newRoute->origin = origin;
        newRoute->destination = dest;
        newRoute->company = company;
        newRoute->date.parse(dateStr);
        
        newRoute->departure.parse(deptStr);
        newRoute->arrival.parse(arrvStr);
        newRoute->cost = cost;
        originPort->addRoute(newRoute);
        addCompany(company);
    }
    
    void addCompany(string& company)
    {
        for (int i = 0; i < companyCount; i++)
        {
            if (companyNames[i] == company)
            {
                return;
            }
        }
        if (companyCount < MaxCompanies)
        {
            companyNames[companyCount] = company;
            companyCount++;
        }
    }
    
    int GetCmpnyIndx(string& company)
    {
        for (int i = 0; i < companyCount; i++)
        {
            if (companyNames[i] == company)
            {
                return i;
            }
        }
        return -1;
    }
    
    string GetCmpnyName(int index)
    {
        if (index >= 0 && index < companyCount)
        {
            return companyNames[index];
        }
        return "Unknown";
    }
    
    void PrintAllPorts()
    {
        cout<<endl<<endl<<"--- PORTS ---"<<endl;
        if (!head)
        {
            cout<<endl<<"No ports."<<endl;
            return;
        }
        PortNode* curr = head;
        int count = 1;
        while (curr)
        {
            cout<<endl<<count++<<". "<<curr->name<<" ($"<<curr->dailyCharge<<"/day)";
            curr = curr->next;
        }
        cout<<endl;
    }
    
    void PrintAllCompanies()
    {
        cout<<endl<<endl<<"--- COMPANIES ---"<<endl;
        if (companyCount == 0)
        {
            cout<<endl<<"No companies."<<endl;
            return;
        }
        for (int i = 0; i < companyCount; i++)
        {
            cout<<endl<<i + 1<<". "<<companyNames[i];
        }
        cout<<endl;
    }
    
    void PrintRoutesFromPort(const string& portName)
    {
        PortNode* port = findPort(portName);
        if (!port)
        {
            cout<<endl<<"Port not found!"<<endl;
            return;
        }
        cout<<endl<<endl<<"--- ROUTES FROM "<<portName<<" ---"<<endl;
        RouteNode* route = port->routes;
        int count = 0;
        while (route)
        {
            count++;
            route->print();
            route = route->next;
        }
        if (count == 0)
        {
            cout<<endl<<"No routes."<<endl;
        }
    }
    
    void PrintPortQs()
    {
        cout<<endl<<endl<<"--- DOCKING QUEUES ---"<<endl;
        PortNode* curr = head;
        int count = 0;
        while (curr)
        {
            if (curr->queueSize > 0)
            {
                count++;
                curr->print();
            }
            curr = curr->next;
        }
        if (count == 0)
        {
            cout<<endl<<"No ships waiting."<<endl;
        }
    }
    
    RouteNode** findDirectRoutes(string& origin,string& dest, Date& date, int& count)
    {
        static RouteNode* results[MaxRoutes];
        count = 0;
        PortNode* originPort = findPort(origin);
        if (!originPort)
        {
            return results;
        }
        RouteNode* route = originPort->routes;
        while (route && count < MaxRoutes)
        {
            if (route->destination == dest && route->date.Eql(date))
            {
                results[count++] = route;
            }
            route = route->next;
        }
        return results;
    }
    
    class UserPreferences
    {
    public:
        int PreferCmpnyIndx;
        string avoidPort;
        int MaxVoyageHrs;
        
        UserPreferences()
        {
            PreferCmpnyIndx = -1;
            MaxVoyageHrs = 0;
        }
        
        bool isRouteAcceptable(RouteNode* route, Graph* graph)
        {
            if (PreferCmpnyIndx >= 0)
            {
                int routeCompanyIndex = graph->GetCmpnyIndx(route->company);
                if (routeCompanyIndex != PreferCmpnyIndx)
                {
                    return false;
                }
            }
            if (!avoidPort.empty())
            {
                if (route->origin == avoidPort || route->destination == avoidPort)
                {
                    return false;
                }
            }
            if (MaxVoyageHrs > 0)
            {
                int routeHours = route->getDuration() / 60;
                if (route->getDuration() % 60 > 0)
                {
                    routeHours++;
                }
                if (routeHours > MaxVoyageHrs)
                {
                    return false;
                }
            }
            return true;
        }
    };
    
    RouteNode** findCheapestPath(string& origin, string& dest, UserPreferences& prefs, int& pathLength)
    {
        static RouteNode* path[MaxRoutes];
        pathLength = 0;
        for (int i = 0; i < portCount; i++)
        {
            distances[i] = 999999;
            prev[i] = -1;
        }
        int startIndex = -1, endIndex = -1;
        for (int i = 0; i < portCount; i++)
        {
            if (portArray[i]->name == origin)
            {
                startIndex = i;
            }
            if (portArray[i]->name == dest)
            {
                endIndex = i;
            }
        }
        if (startIndex == -1 || endIndex == -1)
        {
            return path;
        }
        distances[startIndex] = 0;
        MinHeap heap;
        heap.insert(startIndex, 0);
        while (!heap.isEmpty())
        {
            MinHeap::HeapNode node = heap.extractMin();
            int currentIndex = node.portIndx;
            if (currentIndex == endIndex)
            {
                break;
            }
            PortNode* currentPort = portArray[currentIndex];
            RouteNode* route = currentPort->routes;
            while (route)
            {
                if (!prefs.isRouteAcceptable(route, this))
                {
                    route = route->next;
                    continue;
                }
                int destIndex = -1;
                for (int i = 0; i < portCount; i++)
                {
                    if (portArray[i]->name == route->destination)
                    {
                        destIndex = i;
                        break;
                    }
                }
                if (destIndex == -1)
                {
                    route = route->next;
                    continue;
                }
                int newDist = distances[currentIndex] + route->cost;
                if (newDist < distances[destIndex])
                {
                    distances[destIndex] = newDist;
                    prev[destIndex] = currentIndex;
                    if (heap.contains(destIndex))
                    {
                        heap.decreaseKey(destIndex, newDist);
                    }
                    else
                    {
                        heap.insert(destIndex, newDist);
                    }
                }
                route = route->next;
            }
        }
        if (distances[endIndex] == 999999)
        {
            return path;
        }
        int reversePath[MaxRoutes];
        int revCount = 0;
        int curr = endIndex;
        while (curr != -1)
        {
            reversePath[revCount++] = curr;
            curr = prev[curr];
        }
        for (int i = revCount - 1; i > 0; i--)
        {
            int fromIndex = reversePath[i];
            int toIndex = reversePath[i - 1];
            PortNode* fromPort = portArray[fromIndex];
            RouteNode* bestRoute = 0;
            int bestCost = 999999;
            RouteNode* route = fromPort->routes;
            while (route)
            {
                if (route->destination == portArray[toIndex]->name && prefs.isRouteAcceptable(route, this))
                {
                    if (route->cost < bestCost)
                    {
                        bestCost = route->cost;
                        bestRoute = route;
                    }
                }
                route = route->next;
            }
            if (bestRoute)
            {
                path[pathLength++] = bestRoute;
            }
        }
        return path;
    }
    
    RouteNode** findFastestPath(string& origin,string& dest, UserPreferences& prefs, int& pathLength)
    {
        static RouteNode* path[MaxRoutes];
        pathLength = 0;
        for (int i = 0; i < portCount; i++)
        {
            distances[i] = 999999;
            prev[i] = -1;
        }
        int startIndex = -1, endIndex = -1;
        for (int i = 0; i < portCount; i++)
        {
            if (portArray[i]->name == origin)
            {
                startIndex = i;
            }
            if (portArray[i]->name == dest)
            {
                endIndex = i;
            }
        }
        if (startIndex == -1 || endIndex == -1)
        {
            return path;
        }
        distances[startIndex] = 0;
        MinHeap heap;
        heap.insert(startIndex, 0);
        while (!heap.isEmpty())
        {
            MinHeap::HeapNode node = heap.extractMin();
            int currentIndex = node.portIndx;
            if (currentIndex == endIndex)
            {
                break;
            }
            PortNode* currentPort = portArray[currentIndex];
            RouteNode* route = currentPort->routes;
            while (route)
            {
                if (!prefs.isRouteAcceptable(route, this))
                {
                    route = route->next;
                    continue;
                }
                int destIndex = -1;
                for (int i = 0; i < portCount; i++)
                {
                    if (portArray[i]->name == route->destination)
                    {
                        destIndex = i;
                        break;
                    }
                }
                if (destIndex == -1)
                {
                    route = route->next;
                    continue;
                }
                int newTime = distances[currentIndex] + route->getDuration();
                if (distances[currentIndex] > 0)
                {
                    newTime += 120;
                }
                if (newTime < distances[destIndex])
                {
                    distances[destIndex] = newTime;
                    prev[destIndex] = currentIndex;
                    if (heap.contains(destIndex))
                    {
                        heap.decreaseKey(destIndex, newTime);
                    }
                    else
                    {
                        heap.insert(destIndex, newTime);
                    }
                }
                route = route->next;
            }
        }
        if (distances[endIndex] == 999999)
        {
            return path;
        }
        int reversePath[MaxRoutes];
        int revCount = 0;
        int curr = endIndex;
        while (curr != -1)
        {
            reversePath[revCount++] = curr;
            curr = prev[curr];
        }
        for (int i = revCount - 1; i > 0; i--)
        {
            int fromIndex = reversePath[i];
            int toIndex = reversePath[i - 1];
            PortNode* fromPort = portArray[fromIndex];
            RouteNode* bestRoute = 0;
            int bestTime = 999999;
            RouteNode* route = fromPort->routes;
            while (route)
            {
                if (route->destination == portArray[toIndex]->name && prefs.isRouteAcceptable(route, this))
                {
                    int routeTime = route->getDuration();
                    if (routeTime < bestTime)
                    {
                        bestTime = routeTime;
                        bestRoute = route;
                    }
                }
                route = route->next;
            }
            if (bestRoute)
            {
                path[pathLength++] = bestRoute;
            }
        }
        return path;
    }
    
    struct ConnectionPath
    {
        RouteNode* routes[5];
        int legCount;
        int totalCost;
        int totalTime;
        
        ConnectionPath()
        {
            legCount = totalCost = totalTime = 0;
            for (int i = 0; i < 5; i++)
            {
                routes[i] = 0;
            }
        }
    };
    
    void findAllValidConnections(string& origin, string& dest, Date& searchDate, UserPreferences& prefs, ConnectionPath* results, int& resultCount, int maxLegs = 3)
    {
        resultCount = 0;
        PortNode* originPort = findPort(origin);
        PortNode* destPort = findPort(dest);
        if (!originPort || !destPort)
        {
            return;
        }
        struct SearchState
        {
            PortNode* currentPort;
            RouteNode* currentRoute;
            RouteNode* path[5];
            int legCount;
            Date arrivalDate;
            Time arrivalTime;
            int totalCost;
        };
        SearchState stack[MaxRoutes];
        int stackTop = -1;
        SearchState startState;
        startState.currentPort = originPort;
        startState.currentRoute = 0;
        startState.legCount = 0;
        startState.arrivalDate = searchDate;
        startState.arrivalTime = Time(0, 0);
        startState.totalCost = 0;
        stack[++stackTop] = startState;
        while (stackTop >= 0 && resultCount < MaxRoutes)
        {
            SearchState curr = stack[stackTop--];
            if (curr.currentPort == destPort && curr.legCount > 0)
            {
                ConnectionPath path;
                path.legCount = curr.legCount;
                path.totalCost = curr.totalCost;
                path.totalTime = 0;
                for (int i = 0; i < curr.legCount; i++)
                {
                    path.routes[i] = curr.path[i];
                    path.totalTime += curr.path[i]->getDuration();
                    if (i < curr.legCount - 1)
                    {
                        path.totalTime += 120;
                    }
                }
                results[resultCount++] = path;
                continue;
            }
            if (curr.legCount >= maxLegs)
            {
                continue;
            }
            RouteNode* route = curr.currentPort->routes;
            while (route)
            {
                if (prefs.isRouteAcceptable(route, this))
                {
                    bool validDeparture = false;
                    if (curr.legCount == 0)
                    {
                        if (route->date.isBefore(searchDate))
                        {
                            route = route->next;
                            continue;
                        }
                        validDeparture = true;
                    }
                    else
                    {
                        Date minDepartDate = curr.arrivalDate;
                        Time minDepartTime = curr.arrivalTime;
                        minDepartTime.fromMin(minDepartTime.toMin() + 120);
                        if (minDepartTime.toMin() >= 24 * 60)
                        {
                            minDepartTime.fromMin(minDepartTime.toMin() - 24 * 60);
                            minDepartDate = minDepartDate.nextDay();
                        }
                        if (route->date.isBefore(minDepartDate))
                        {
                            route = route->next;
                            continue;
                        }
                        if (route->date.Eql(minDepartDate) && route->departure.isBefore(minDepartTime))
                        {
                            route = route->next;
                            continue;
                        }
                        validDeparture = true;
                    }
                    if (validDeparture)
                    {
                        SearchState nextState;
                        nextState.currentPort = findPort(route->destination);
                        nextState.currentRoute = route;
                        nextState.legCount = curr.legCount + 1;
                        nextState.arrivalDate = route->GetArrDate();
                        nextState.arrivalTime = route->arrival;
                        nextState.totalCost = curr.totalCost + route->cost;
                        for (int i = 0; i < curr.legCount; i++)
                        {
                            nextState.path[i] = curr.path[i];
                        }
                        nextState.path[curr.legCount] = route;
                        if (stackTop < MaxRoutes - 1)
                        {
                            stack[++stackTop] = nextState;
                        }
                    }
                }
                route = route->next;
            }
        }
    }
    
    SimpleMultiLegJourney* createSimpleMultiLegJourney(string* ports, int numPorts, string& dateStr, UserPreferences& prefs)
    {
        if (numPorts < 2)
        {
            return 0;
        }
        SimpleMultiLegJourney* journey = new SimpleMultiLegJourney();
        Date currentDate;
        currentDate.parse(dateStr);
        for (int i = 0; i < numPorts - 1; i++)
        {
            string origin = ports[i];
            string dest = ports[i + 1];
            int routeCount = 0;
            RouteNode** routes = findDirectRoutes(origin, dest, currentDate, routeCount);
            if (routeCount == 0)
            {
                PortNode* originPort = findPort(origin);
                if (!originPort)
                {
                    delete journey;
                    return 0;
                }
                RouteNode* route = originPort->routes;
                RouteNode* selectedRoute = 0;
                while (route)
                {
                    if (route->destination == dest && prefs.isRouteAcceptable(route, this))
                    {
                        selectedRoute = route;
                        break;
                    }
                    route = route->next;
                }
                if (!selectedRoute)
                {
                    delete journey;
                    return 0;
                }
                journey->addLeg(selectedRoute);
                currentDate = selectedRoute->GetArrDate();
            }
            else
            {
                RouteNode* selectedRoute = 0;
                for (int j = 0; j < routeCount; j++)
                {
                    if (prefs.isRouteAcceptable(routes[j], this))
                    {
                        selectedRoute = routes[j];
                        break;
                    }
                }
                if (!selectedRoute && routeCount > 0)
                {
                    selectedRoute = routes[0];
                }
                if (selectedRoute)
                {
                    journey->addLeg(selectedRoute);
                    currentDate = selectedRoute->GetArrDate();
                }
                else
                {
                    delete journey;
                    return 0;
                }
            }
        }
        return journey;
    }
    
    bool loadPortCharges(const string& filename)
    {
        ifstream file(filename.c_str());
        if (!file.is_open())
        {
            cout<<endl<<"Cannot open file: "<<filename<<endl;
            return false;
        }
        string line;
        int count = 0;
        while (getline(file, line))
        {
            if (line.empty())
            {
                continue;
            }
            string portName;
            string chargeStr;
            int i = 0;
            while (i < line.length() && line[i] != ' ' && line[i] != '\t')
            {
                portName += line[i++];
            }
            while (i < line.length() && (line[i] == ' ' || line[i] == '\t'))
            {
                i++;
            }
            while (i < line.length() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
            {
                chargeStr += line[i++];
            }
            int charge = strngToint(chargeStr);
            if (!portName.empty() && charge > 0)
            {
                addPort(portName, charge);
                count++;
            }
        }
        file.close();
        cout<<endl<<"Loaded "<<count<<" ports from "<<filename;
        return true;
    }
    
    bool loadRoutes(const string& filename)
    {
        ifstream file(filename.c_str());
        if (!file.is_open())
        {
            cout<<endl<<"Cannot open file: "<<filename<<endl;
            return false;
        }
        string line;
        int count = 0;
        while (getline(file, line))
        {
            if (line.empty())
            {
                continue;
            }
            string origin, dest, dateStr, deptStr, arrvStr, costStr, company;
            int field = 0;
            int i = 0;
            while (i < line.length())
            {
                while (i < line.length() && (line[i] == ' ' || line[i] == '\t'))
                {
                    i++;
                }
                if (i >= line.length())
                {
                    break;
                }
                string currentField;
                while (i < line.length() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
                {
                    currentField += line[i++];
                }
                switch (field)
                {
                    case 0:
                        origin = currentField;
                        break;
                    case 1:
                        dest = currentField;
                        break;
                    case 2:
                        dateStr = currentField;
                        break;
                    case 3:
                        deptStr = currentField;
                        break;
                    case 4:
                        arrvStr = currentField;
                        break;
                    case 5:
                        costStr = currentField;
                        break;
                    case 6:
                        company = currentField;
                        break;
                }
                field++;
            }
            int cost = strngToint(costStr);
            if (!origin.empty() && !dest.empty() && cost > 0)
            {
                addRoute(origin, dest, dateStr, deptStr, arrvStr, cost, company);
                count++;
            }
        }
        file.close();
        cout<<endl<<"Loaded "<<count<<" routes from "<<filename<<endl;
        return true;
    }
    
    void simulateDockingQueues()
    {
        cout<<endl<<endl<<"--- SIMULATING DOCKING QUEUES ---"<<endl;
        PortNode* curr = head;
        while (curr)
        {
            if (curr->queueSize > 0)
            {
                cout<<endl<<"Processing queue at "<<curr->name<<"..."<<endl;
                curr->RemoveFromQ();
                cout<<endl<<"  One ship processed. "<<curr->queueSize<<" remaining."<<endl;
            }
            curr = curr->next;
        }
    }
    
    void GenerateCmpnySubgraph(int companyIndex)
    {
        if (companyIndex < 0 || companyIndex >= companyCount)
        {
            cout<<endl<<"Invalid company index!"<<endl;
            return;
        }
        cout<<endl<<endl<<"--- SUBGRAPH FOR "<<companyNames[companyIndex]<<" ---"<<endl;
        int routeCount = 0;
        PortNode* curr = head;
        while (curr)
        {
            RouteNode* route = curr->routes;
            bool portHasRoutes = false;
            while (route)
            {
                if (GetCmpnyIndx(route->company) == companyIndex)
                {
                    if (!portHasRoutes)
                    {
                        cout<<endl<<endl<<"Port: "<<curr->name;
                        portHasRoutes = true;
                    }
                    route->print();
                    routeCount++;
                }
                route = route->next;
            }
            curr = curr->next;
        }
        if (routeCount == 0)
        {
            cout<<endl<<"No routes found."<<endl;
        }
        else
        {
            cout<<endl<<endl<<"Total routes: "<<routeCount<<endl;
        }
    }
    
    int getPortCount() const
    {
        return portCount;
    }
    
    int getCompanyCount() const
    {
        return companyCount;
    }
    
    ~Graph()
    {
        PortNode* curr = head;
        while (curr)
        {
            PortNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
};

class NavigationSys
{
private:
    Graph graph;
    Graph::UserPreferences userPrefs;
    bool dataLoaded;
    
    void displayMainMenu()
    {
        cout<<endl<<endl<<"----------------------------------------"<<endl;
        cout<<"     OCEAN ROUTE NAVIGATION SYSTEM"<<endl;
        cout<<"----------------------------------------"<<endl;
        cout<<" 1. Load Data Files"<<endl;
        cout<<" 2. Display All Ports"<<endl;
        cout<<" 3. Display All Shipping Companies"<<endl;
        cout<<" 4. Display Routes from a Port"<<endl;
        cout<<" 5. Search and Book Route"<<endl;
        cout<<" 6. Find Cheapest Route"<<endl;
        cout<<" 7. Find Fastest Route"<<endl;
        cout<<" 8. Set User Preferences"<<endl;
        cout<<" 9. Manage Docking Queues"<<endl;
        cout<<"10. Generate Subgraph by Company"<<endl;
        cout<<"11. Simple Multi-leg Journey"<<endl;
        cout<<" 0. Exit"<<endl;
        cout<<"----------------------------------------"<<endl;
        cout<<"Enter choice: ";
    }
    
    void loadDataFiles()
    {
        graph.loadPortCharges("PortCharges.txt");
        graph.loadRoutes("Routes.txt");
        dataLoaded = true;
        cout<<"Data loaded!"<<endl;
    }
    
    void searchAndBookRoute()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        string origin, dest, dateStr;
        cout<<endl<<"Enter origin port: ";
        cin>>origin;
        cout<<"Enter destination port: ";
        cin>>dest;
        cout<<"Enter date (DD/MM/YYYY): ";
        cin>>dateStr;
        Date searchDate;
        searchDate.parse(dateStr);
        int directRouteCount = 0;
        RouteNode** directRoutes = graph.findDirectRoutes(origin, dest, searchDate, directRouteCount);
        if (directRouteCount > 0)
        {
            cout<<endl<<endl<<"--- DIRECT ROUTES ---"<<endl;
            for (int i = 0; i < directRouteCount; i++)
            {
                if (!userPrefs.isRouteAcceptable(directRoutes[i], &graph))
                {
                    continue;
                }
                cout<<endl<<endl<<"Route "<<i + 1<<":";
                directRoutes[i]->print();
            }
            cout<<endl<<endl<<"Select route (1-"<<directRouteCount<<", 0 for connecting routes): ";
            int choice;
            cin>>choice;
            if (choice >= 1 && choice <= directRouteCount)
            {
                RouteNode* selected = directRoutes[choice - 1];
                cout<<endl<<endl<<"--- BOOKED ---"<<endl;
                selected->print();
                cout<<endl<<endl<<"Booking confirmed!"<<endl;
                return;
            }
        }
       
        Graph::ConnectionPath validPaths[MaxRoutes];
        int validPathCount = 0;
        graph.findAllValidConnections(origin, dest, searchDate, userPrefs, validPaths, validPathCount, 3);
        if (validPathCount == 0)
        {
            cout<<endl<<"No valid routes found."<<endl;
            return;
        }
        cout<<endl<<endl<<"--- "<<validPathCount<<" VALID ROUTES ---"<<endl;
        for (int i = 0; i < validPathCount; i++)
        {
            cout<<endl<<endl<<"--- OPTION "<<i + 1<<" ---"<<endl;
            cout<<endl<<"Legs: "<<validPaths[i].legCount;
            cout<<" | Cost: $"<<validPaths[i].totalCost;
            cout<<" | Time: "<<validPaths[i].totalTime / 60<<"h "<<validPaths[i].totalTime % 60<<"m";
            for (int j = 0; j < validPaths[i].legCount; j++)
            {
                cout<<endl<<endl<<"Leg "<<j + 1<<":";
                validPaths[i].routes[j]->print();
                if (j < validPaths[i].legCount - 1)
                {
                    cout<<endl<<"  Layover: 2 hours";
                }
            }
        }
        cout<<endl<<endl<<"Select route (1-"<<validPathCount<<", 0 to cancel): ";
        int routeChoice;
        cin>>routeChoice;
        if (routeChoice >= 1 && routeChoice <= validPathCount)
        {
        	
            int selectedIndex = routeChoice - 1;
            cout<<endl<<endl<<"--- BOOKED ---"<<endl;
            cout<<endl<<"Legs: "<<validPaths[selectedIndex].legCount;
            cout<<endl<<"Cost: $"<<validPaths[selectedIndex].totalCost;
            cout<<endl<<"Time: "<<validPaths[selectedIndex].totalTime / 60<<"h "<<validPaths[selectedIndex].totalTime % 60<<"m";
            cout<<endl<<endl<<"Details:";
            for (int j = 0; j < validPaths[selectedIndex].legCount; j++)
            {
                cout<<endl<<endl<<"Leg "<<j + 1<<":";
                validPaths[selectedIndex].routes[j]->print();
            }
            cout<<endl<<endl<<"Booking confirmed!"<<endl;
        }
    }
    
    void findCheapestRoute()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        string origin, dest;
        cout<<endl<<"Enter origin port: ";
        cin>>origin;
        cout<<"Enter destination port: ";
        cin>>dest;
        
        int pathLength = 0;
        RouteNode** path = graph.findCheapestPath(origin, dest, userPrefs, pathLength);
        if (pathLength == 0)
        {
            cout<<endl<<"No route found"<<endl;
            return;
        }
        cout<<endl<<endl<<"--- CHEAPEST ROUTE ---"<<endl;
        int totalCost = 0;
        int totalTime = 0;
        for (int i = 0; i < pathLength; i++)
        {
            cout<<endl<<endl<<"Leg "<<i + 1<<":";
            path[i]->print();
            totalCost += path[i]->cost;
            totalTime += path[i]->getDuration();
            if (i < pathLength - 1)
            {
                totalTime += 120;
            }
        }
        cout<<endl<<endl<<"--- SUMMARY ---"<<endl;
        cout<<endl<<"Legs: "<<pathLength;
        cout<<endl<<"Cost: $"<<totalCost;
        cout<<endl<<"Time: "<<totalTime / 60<<"h "<<totalTime % 60<<"m";
    }
    
    void findFastestRoute()
    {
        if (!dataLoaded)
        
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        string origin, dest;
        cout<<endl<<"Enter origin port: ";
        cin>>origin;
        cout<<"Enter destination port: ";
        cin>>dest;
        int pathLength = 0;
        RouteNode** path = graph.findFastestPath(origin, dest,userPrefs, pathLength);
        if (pathLength == 0)
        
        {
            cout<<endl<<"No route found."<<endl;
            return;
        }
        cout<<endl<<endl<<"--- FASTEST ROUTE ---"<<endl;
        int totalCost = 0;
        int totalTime = 0;
        for (int i = 0; i < pathLength; i++)
        {
            cout<<endl<<endl<<"Leg "<<i + 1<<":";
            path[i]->print();
            totalCost += path[i]->cost;
            totalTime += path[i]->getDuration();
            if (i < pathLength - 1)
            {
                totalTime += 120;
            }
        }
        
        cout<<endl<<endl<<"--- SUMMARY ---"<<endl;
        cout<<endl<<"Legs: "<<pathLength;
        cout<<endl<<"Cost: $"<<totalCost;
        cout<<endl<<"Time: "<<totalTime / 60<<"h "<<totalTime % 60<<"m";
    }
    
    void setUserPreferences()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        int choice;
        do
        {
            cout<<endl<<endl<<"--- PREFERENCES ---"<<endl;
            cout<<"1. Set Preferred Company"<<endl;
            cout<<"2. Set Port to Avoid"<<endl;
            cout<<"3. Set Maximum Voyage Hours"<<endl;
            cout<<"4. View Curr Preferences"<<endl;
            cout<<"5. Clear Preferences"<<endl;
            cout<<"6. Back to Main Menu"<<endl;
            cout<<"Enter choice: ";
            cin>>choice;
            switch (choice)
            {
                case 1:
                {
                    graph.PrintAllCompanies();
                    cout<<endl<<"Enter company number (0 for none): ";
                    int compNum;
                    cin>>compNum;
                    if (compNum == 0)
                    {
                        userPrefs.PreferCmpnyIndx = -1;
                        cout<<endl<<"Company preference cleared"<<endl;
                    }
                    else if (compNum >= 1 && compNum <= graph.getCompanyCount())
                    {
                        userPrefs.PreferCmpnyIndx = compNum - 1;
                        cout<<endl<<"Preferred company set"<<endl;
                    }
                    else
                    {
                        cout<<endl<<"Invalid!"<<endl;
                    }
                    break;
                }
                case 2:
                {
                    string portName;
                    cout<<endl<<"Enter port to avoid (or 'none'): ";
                    cin>>portName;
                    if (portName == "none")
                    {
                        userPrefs.avoidPort.clear();
                        cout<<endl<<"Port avoidance cleared"<<endl;
                    }
                    else
                    {
                        userPrefs.avoidPort = portName;
                        
                        cout<<endl<<"Port added to avoid list"<<endl;
                    }
                    break;
                }
                case 3:
                {
                    cout<<endl<<"Enter max voyage hours (0 for no limit): ";
                    cin>>userPrefs.MaxVoyageHrs;
                    cout<<endl<<"Maximum voyage hours set"<<endl;
                    break;
                    
                }
                
                case 4:
                {
                    cout<<endl<<"--- CURRENT PREFERENCES ---"<<endl;
                    if (userPrefs.PreferCmpnyIndx >= 0)
                    {
                        cout<<endl<<"Preferred Company: "<<graph.GetCmpnyName(userPrefs.PreferCmpnyIndx)<<endl;
                    }
                    else
                    {
                        cout<<endl<<"Preferred Company: None"<<endl;
                    }
                    if (!userPrefs.avoidPort.empty())
                    {
                        cout<<endl<<"Avoid Port: "<<userPrefs.avoidPort<<endl;
                    }
                    else
                    {
                        cout<<endl<<"Avoid Port: None"<<endl;
                    }
                    if (userPrefs.MaxVoyageHrs > 0)
                    {
                        cout<<endl<<"Max Voyage Hours: "<<userPrefs.MaxVoyageHrs<<endl;
                    }
                    else
                    {
                        cout<<endl<<"Max Voyage Hours: No limit"<<endl;
                    }
                    break;
                }
                
                case 5:
                {
                    userPrefs = Graph::UserPreferences();
                    cout<<endl<<"All preferences cleared!"<<endl;
                    break;
                }
            }
        }
        while (choice != 6);
    }
    
    void ManageDockingQs()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        int choice;
        do
        {
            cout<<endl<<endl<<"--- DOCKING QUEUES ---"<<endl;
            cout<<"1. View All Port Queues"<<endl;
            cout<<"2. Add Ship to Queue"<<endl;
            cout<<"3. Process Ships from Queues"<<endl;
            cout<<"4. Back to Main Menu"<<endl;
            cout<<"Enter choice: ";
            cin>>choice;
            switch (choice)
            {
                case 1:
                    graph.PrintPortQs();
                    break;
                case 2:
                {
                    string portName, SName, company;
                    cout<<endl<<"Enter port name: ";
                    cin>>portName;
                    cout<<"Enter ship name: ";
                    cin>>SName;
                    cout<<"Enter company: ";
                    cin>>company;
                    PortNode* port = graph.findPort(portName);
                    if (port)
                    {
                        port->addToQ(SName, company);
                        cout<<endl<<"Ship added!"<<endl;
                    }
                    else
                    {
                        cout<<endl<<"Port not found!"<<endl;
                    }
                    break;
                }
                case 3:
                    graph.simulateDockingQueues();
                    break;
            }
        }
        while (choice != 4);
    }
    
    void generateSubgraph()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        graph.PrintAllCompanies();
        cout<<endl<<endl<<"Enter company number: ";
        int compNum;
        cin>>compNum;
        if (compNum >= 1 && compNum <= graph.getCompanyCount())
        {
            graph.GenerateCmpnySubgraph(compNum - 1);
        }
        else
        {
            cout<<endl<<"Invalid!"<<endl;
        }
    }
    
    void PrintSysStatistics()
    {
        cout<<endl<<endl<<"--- STATISTICS ---"<<endl;
        cout<<endl<<"Ports: "<<graph.getPortCount();
        cout<<endl<<"Companies: "<<graph.getCompanyCount();
        cout<<endl<<"Data loaded: "<<(dataLoaded ? "Yes" : "No")<<endl;
    }
    
    void simpleMultiLegJourney()
    {
        if (!dataLoaded)
        {
            cout<<endl<<"Load data first!"<<endl;
            return;
        }
        
        int numLegs;
        cout<<endl<<"--- SIMPLE MULTI-LEG JOURNEY ---"<<endl;
        cout<<"Enter number of legs (2-10): ";
        cin>>numLegs;
        if (numLegs < 2 || numLegs > 10)
        {
            cout<<endl<<"Invalid number of legs!"<<endl;
            return;
        }
        
        string ports[10];
        string dateStr;
        cout<<endl<<"Enter starting date (DD/MM/YYYY): ";
        cin>>dateStr;
        
        cout<<endl;
        cout<<"Enter port names in sequence:"<<endl;
        for (int i = 0; i < numLegs + 1; i++)
        {
            cout<<"Port "<<i + 1<<": ";
            cin>>ports[i];
        }
        SimpleMultiLegJourney* journey = graph.createSimpleMultiLegJourney(ports, numLegs + 1, dateStr, userPrefs);
        if (journey)
        {
            cout<<endl<<"--- MULTI-LEG JOURNEY CREATED ---"<<endl;
            journey->print();
            cout<<endl<<endl<<"Book this journey? (1=Yes, 0=No): ";
            int choice;
            cin>>choice;
            if (choice == 1)
            {
                cout<<endl<<"--- JOURNEY BOOKED ---"<<endl;
                journey->print();
                cout<<endl<<endl<<"Booking confirmed!"<<endl;
            }
            delete journey;
        }
        else
        {
            cout<<endl<<"Can't create journey, some routes may not exist."<<endl;
        }
    }
    
public:
    NavigationSys(): dataLoaded(false)
    {
        srand(time(0));
    }
    
    void run()
    {
        cout<<endl<<"----------------------------------------"<<endl;
        cout<<"   OCEAN ROUTE NAVIGATION SYSTEM"<<endl;
        cout<<"----------------------------------------"<<endl;
        int choice;
        do
        {
            displayMainMenu();
            cin>>choice;
            switch (choice)
            {
                case 1:
                    loadDataFiles();
                    break;
                case 2:
                    graph.PrintAllPorts();
                    break;
                case 3:
                    graph.PrintAllCompanies();
                    break;
                case 4:
                {
                    string portName;
                    cout<<endl<<"Enter port name: ";
                    cin>>portName;
                    graph.PrintRoutesFromPort(portName);
                    break;
                }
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
                    setUserPreferences();
                    break;
                case 9:
                    ManageDockingQs();
                    break;
                case 10:
                    generateSubgraph();
                    break;
            
                case 11:
                    simpleMultiLegJourney();
                    break;
                case 0:
                    cout<<endl<<endl;
                    cout<<"----------------------------------------"<<endl;
                    break;
                default:
                    cout<<endl<<"Invalid choice!"<<endl;
            }
        }
        while (choice != 0);
    }
};

int main()
{
    NavigationSys system;
    system.run();
    return 0;
}
