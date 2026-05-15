#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

/* ================= STRUCT DEFINITIONS ================= */

struct Event {
    int eventID;
    string name;
    string category;
    int OPrice;
    int VIPPrice;
    int capacity;
    int vipCapacity;
    int ordinaryCapacity;
    int ordinaryBooked;
    int vipBooked;
    int revenue;
    Event* next;
};

struct Ticket {
    int ticketID;
    int eventID;
    string name;
    string cnic;
    bool vip;
    bool used;
    Ticket* next;
};

struct TicketBlackListNode {
    int ticketID;
    TicketBlackListNode* next;
};

struct UserBlackListNode {
    string cnic;
    UserBlackListNode* next;
};

struct Node {
    int ticketID;
    Node* next;
};

struct Feedback {
    int eventID;
    int rating;
    string comments;
    Feedback* next;
};

/* ================= GLOBAL HEAD POINTERS ================= */

Event* eventHead = nullptr;
Event* archiveEventHead=nullptr;
Ticket* ticketHead = nullptr;

TicketBlackListNode* ticketBlackListHead = nullptr;
UserBlackListNode* userBlackListHead = nullptr;
Node* vipQueue = nullptr;
Node* normalQueue = nullptr;
Node* insideList = nullptr;
Node* undoList = nullptr;
Feedback* feedbackHead = nullptr;

int nextEventID = 1;
int nextTicketID = 1000;

/* ================= EVENT FUNCTIONS ================= */

void createEvent() {
    Event* e = new Event;
    e->eventID = nextEventID++;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Event name: ";
    getline(cin, e->name);

    while (true){
        int cat;
        cout<<"\n---Choose Category---";
        cout<<"\n1. Music";
        cout<<"\n2. Festival";
        cout<<"\n3. Sports";
        cout<<"\n4. Conference";
        cout<<"\n5. Other";
        cout<<"\nEnter Choice: ";
        cin>>cat;

        switch(cat) {
            case 1:
                e->category="Music";
                break;
            case 2:
                e->category="Festival";
                break;
            case 3:
                e->category="Sports";
                break;
            case 4:
                e->category="Conference";
                break;
            case 5:
                e->category="Other";
                break;
            default:
                cout<<"Invalid Entry! Try Again!";
                break;
        }
        if (!(e->category.empty())) {
            break;
        }
    }

    cout<<"Enter Ordinary Ticket Capacity: ";
    while (!(cin >> e->ordinaryCapacity) || e->ordinaryCapacity <= 0) {
        cout << "Invalid Input! Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout<<"Enter VIP Ticket Capacity: ";
    while (!(cin >> e->vipCapacity) || e->vipCapacity <= 0) {
        cout << "Invalid Input! Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    e->capacity = e->ordinaryCapacity + e->vipCapacity;

    cout<<"Enter Ordinary Ticket Price: ";
    while (!(cin >> e->OPrice) || e->OPrice <= 0) {
        cout << "Invalid Price! Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout<<"Enter VIP Ticket Price: ";
    while (!(cin >> e->VIPPrice) || e->VIPPrice <= 0) {
        cout << "Invalid Price! Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    e->vipBooked = 0;
    e->ordinaryBooked=0;
    e->revenue= 0;
    e->next = eventHead;
    eventHead = e;
    cout << "Event created. ID = " << e->eventID << endl;
}

Event* findEvent(int id) {
    Event* t = eventHead;
    while (t) {
        if (t->eventID == id) {
            return t;
        }
        t = t->next;
    }
    return nullptr;
}

Event* findEventByName(string key) {
    Event* t = eventHead;
    transform(key.begin(), key.end(), key.begin(), ::tolower);
    while (t) {
        string temp = t->name;
        transform(temp.begin(), temp.end(), temp.begin(), ::tolower);
        if (temp == key) {
            return t;
        }
        t = t->next;
    }
    return nullptr;
}

Ticket* findTicket(int key);

bool insideEvent(int eID) {
    Node* temp = insideList;
    while (temp) {
        Ticket* t = findTicket(temp->ticketID);
        if (t && t->eventID == eID) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void deleteAllTicketsByEvent(int eID);

void archiveEvent() {
    int key;
    cout<<"Enter Event ID to Archive: ";
    cin>>key;
    Event* e = findEvent(key);
    if (e!=nullptr) {
        if (insideEvent(e->eventID)) {
            cout << "Cannot archive event. Attendees are currently inside the event.\n";
            return;
        }
        Event* temp=eventHead;
        if (temp==e) {
            deleteAllTicketsByEvent(e->eventID);
            eventHead = eventHead->next;
            temp->next=archiveEventHead;
            archiveEventHead=temp;
            cout << "Event Archived!";
            return;
        }
        while (temp->next!=e) {
            temp = temp->next;
        }
        deleteAllTicketsByEvent(e->eventID);
        temp->next=e->next;
        e->next=archiveEventHead;
        archiveEventHead=e;
        cout<<"Event Archived!";
        return;
    }
    else {
        cout<<"Event does not Exist!";
    }
}

void viewActiveEventsAdmin() {

    if (eventHead) {
        Event* temp=eventHead;
        cout<<"\n\nAll Active Events: \n";
        while (temp!=nullptr) {
            cout<<"\n=======================================\n";
            cout<<"Event ID: "<<temp->eventID<<endl;
            cout<<"Event Name: "<<temp->name<<endl;
            cout<<"Event Category: "<<temp->category<<endl;
            cout<<"Event Capacity: "<<temp->capacity<<endl;
            cout<<"Ordinary Ticket Capacity: "<<temp->ordinaryCapacity<<endl;
            cout<<"VIP Ticket Capacity: "<<temp->vipCapacity<<endl;
            cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
            cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
            cout<<"Total Tickets Booked: "<<temp->ordinaryBooked+temp->vipBooked<<endl;
            cout<<"Ordinary Booked: "<<temp->ordinaryBooked<<endl;
            cout<<"VIP Booked: "<<temp->vipBooked<<endl;
            temp=temp->next;
        }
        cout<<"\nAll Events Have been Displayed!";
    }
    else {
        cout<<"Active Events do not Exist!";
    }

}

void viewActiveEventsMember() {

    if (eventHead) {
        Event* temp=eventHead;
        cout<<"\n\nAll Active Events: \n";
        while (temp!=nullptr) {
            cout<<"\n=======================================\n";
            cout<<"Event ID: "<<temp->eventID<<endl;
            cout<<"Event Name: "<<temp->name<<endl;
            cout<<"Event Category: "<<temp->category<<endl;
            cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
            cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
            if (temp->ordinaryBooked+temp->vipBooked>=temp->capacity) {
                cout<<"Status: Fully Booked!";
            }
            else {
                cout<<"Status: Tickets Available!";
            }
            temp=temp->next;
        }
        cout<<"\nAll Events Have been Displayed!";
    }
    else {
        cout<<"Active Events do not Exist!";
    }

}

void viewArchivedEvents() {
    if (archiveEventHead) {
        Event* temp=archiveEventHead;
        cout<<"\n\nAll Archived Events: \n";
        while (temp!=nullptr) {
            cout<<"\n=======================================\n";
            cout<<"Event ID: "<<temp->eventID<<endl;
            cout<<"Event Name: "<<temp->name<<endl;
            cout<<"Event Category: "<<temp->category<<endl;
            cout<<"Event Capacity: "<<temp->capacity<<endl;
            cout<<"Ordinary Ticket Capacity: "<<temp->ordinaryCapacity<<endl;
            cout<<"VIP Ticket Capacity: "<<temp->vipCapacity<<endl;
            cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
            cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
            cout<<"Total Tickets Booked: "<<temp->ordinaryBooked+temp->vipBooked<<endl;
            cout<<"Ordinary Booked: "<<temp->ordinaryBooked<<endl;
            cout<<"VIP Booked: "<<temp->vipBooked<<endl;
            cout<<"Event Revenue: "<<temp->revenue<<"$"<<endl;
            temp=temp->next;
        }
        cout<<"\nAll Archived Events Have been Displayed!";
    }
    else {
        cout<<"Archived Events do not Exist!";
    }
}

void searchEventByName() {
    string key;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<"Enter Name of Event: ";
    getline(cin,key);

    Event* temp=findEventByName(key);
    if (temp==nullptr) {
        cout<<"Match Not Found!";
        return;
    }
    else {
        cout<<"Match Found!";
        cout<<"\n==============================================";
        cout<<"\nEvent ID: "<<temp->eventID<<endl;
        cout<<"Event Name: "<<temp->name<<endl;
        cout<<"Event Category: "<<temp->category<<endl;
        cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
        cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
        if (temp->ordinaryBooked+temp->vipBooked>=temp->capacity) {
            cout<<"Status: Fully Booked!";
        }
        else {
            cout<<"Status: Tickets Available!";
        }
    }

}

void filterByCategory() {
    int choice=0;
    cout<<"\n==========Filter By Category===========";
    cout<<"\n1. Music";
    cout<<"\n2. Festival";
    cout<<"\n3. Sports";
    cout<<"\n4. Conference";
    cout<<"\n5. Other";
    cout<<"\nEnter Choice: ";
    cin>>choice;
    string cat;

    switch(choice) {
        case 1:
            cat="Music";
            break;
        case 2:
            cat="Festival";
            break;
        case 3:
            cat="Sports";
            break;
        case 4:
            cat="Conference";
            break;
        case 5:
            cat="Other";
            break;
        default:
            cout<<"Invalid Entry!!!";
            return;
    }

    Event* temp=eventHead;
    int check=-1;
    while (temp!=nullptr) {
        if (temp->category==cat) {
            check=0;
            cout<<"\n==============================================";
            cout<<"\nEvent ID: "<<temp->eventID<<endl;
            cout<<"Event Name: "<<temp->name<<endl;
            cout<<"Event Category: "<<temp->category<<endl;
            cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
            cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
            if (temp->ordinaryBooked+temp->vipBooked>=temp->capacity) {
                cout<<"Status: Fully Booked!";
            }
            else {
                cout<<"Status: Tickets Available!";
            }
        }
        temp=temp->next;
    }
    if (check==-1) {
        cout<<"No Events Found For Given Category!";
    }

}

void viewAvailableEvents() {
    Event* temp=eventHead;
    int check=-1;
    cout<<"\nAvailable Events: ";
    while (temp!=nullptr) {
        if (temp->ordinaryBooked+temp->vipBooked<temp->capacity) {
            check=0;
            cout<<"\n\n==============================================";
            cout<<"\nEvent ID: "<<temp->eventID<<endl;
            cout<<"Event Name: "<<temp->name<<endl;
            cout<<"Event Category: "<<temp->category<<endl;
            cout<<"Ordinary Ticket Price: "<<temp->OPrice<<"$"<<endl;
            cout<<"VIP Ticket Price: "<<temp->VIPPrice<<"$"<<endl;
            cout<<"Status: Tickets Available!";
        }
        temp=temp->next;
    }
    if (check==-1) {
        cout<<"No Available Events Found!";
    }
}

void filterByPrice() {
    vector<Event*> events;
    Event* temp=eventHead;
    while (temp!=nullptr) {
        events.push_back(temp);
        temp=temp->next;
    }

    sort(events.begin(), events.end(), [](Event* a, Event* b) {
        return a->OPrice < b->OPrice;
    });

    cout<<"\nEvents Sorted By Price (Low to High): ";
    for (Event* e : events) {
        cout<<"\n\n==============================================";
        cout<<"\nEvent ID: "<<e->eventID<<endl;
        cout<<"Event Name: "<<e->name<<endl;
        cout<<"Event Category: "<<e->category<<endl;
        cout<<"Ordinary Ticket Price: "<<e->OPrice<<"$"<<endl;
        cout<<"VIP Ticket Price: "<<e->VIPPrice<<"$"<<endl;
        if (e->ordinaryBooked+e->vipBooked>=e->capacity) {
            cout<<"Status: Fully Booked!";
        }
        else {
            cout<<"Status: Tickets Available!";
        }
    }
}

/* ================= TICKET FUNCTIONS ================= */

bool findTicketInQueue(Node * node, int tid);

void viewTicketsByEvent() {
    int eid;
    cout << "Enter Event ID: ";
    cin >> eid;

    Ticket* t = ticketHead;
    bool found = false;
    while (t) {
        if (t->eventID == eid) {
            found = true;
            cout << "\nTicket ID: " << t->ticketID << endl;
            cout << "Name: " << t->name << endl;
            cout << "CNIC: " << t->cnic << endl;
            cout << "VIP: " << (t->vip ? "Yes" : "No") << endl;
            cout << "Used: " << (t->used ? "Yes" : "No") << endl;
        }
        t = t->next;
    }
    if (!found) {
        cout << "No tickets found for the given Event ID.\n";
    }
}

void viewVIPTicketsByEvent() {
    int eid;
    cout << "Enter Event ID: ";
    cin >> eid;

    Ticket* t = ticketHead;
    bool found = false;
    while (t) {
        if (t->eventID == eid && t->vip) {
            found = true;
            cout << "\nTicket ID: " << t->ticketID << endl;
            cout << "Name: " << t->name << endl;
            cout << "CNIC: " << t->cnic << endl;
            cout << "Used: " << (t->used ? "Yes" : "No") << endl;
        }
        t = t->next;
    }
    if (!found) {
        cout << "No VIP tickets found for the given Event ID.\n";
    }
}

void viewOrdinaryTicketsByEvent() {
    int eid;
    cout << "Enter Event ID: ";
    cin >> eid;

    Ticket* t = ticketHead;
    bool found = false;
    while (t) {
        if (t->eventID == eid && !t->vip) {
            found = true;
            cout << "\nTicket ID: " << t->ticketID << endl;
            cout << "Name: " << t->name << endl;
            cout << "CNIC: " << t->cnic << endl;
            cout << "Used: " << (t->used ? "Yes" : "No") << endl;
        }
        t = t->next;
    }
    if (!found) {
        cout << "No ordinary tickets found for the given Event ID.\n";
    }
}

Ticket* findTicket(int key) {
    Ticket* t = ticketHead;
    while (t) {
        if (t->ticketID == key) {
            return t;
        }
        t = t->next;
    }
    return nullptr;
}

bool InBlackList(string cnic);

void bookTicket() {
    int eid, vip;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<"Enter Your Name: ";
    string name;
    getline(cin, name);

    cout<<"Enter Your CNIC: ";
    string cnic;
    getline(cin, cnic);

    if (InBlackList(cnic)) {
        cout << "Booking failed. CNIC is blacklisted due to fraud.\n";
        return;
    }

    cout << "Enter Event ID: ";
    cin >> eid;

    Event* e = findEvent(eid);
    if (!e) {
        cout << "Booking failed.\n";
        return;
    }

    if (e->ordinaryBooked + e->vipBooked >= e->capacity) {
        cout << "Booking failed. Event is fully booked.\n";
        return;
    }

    cout << "VIP ticket? (1=Yes, 0=No): ";

    while (!(cin >> vip) || vip!=0 && vip!=1) {
        cout << "Invalid Input! Please Enter a Valid Choice: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    if (vip==1) {
        if (e->vipBooked>=e->vipCapacity) {
            cout << "Booking failed. No VIP tickets available.\n";
            return;
        }

        string payment;
        cout<<"Confirm Payment(Enter \"CONFIRM\"): ";
        cin>>payment;
        if (payment!="CONFIRM") {
            cout<<"Payment Failed! Booking Cancelled!";
            return;
        }
        e->revenue+=e->VIPPrice;
        e->vipBooked++;
    }
    else {
        if (e->ordinaryBooked>=e->ordinaryCapacity) {
            cout << "Booking failed. No ordinary tickets available.\n";
            return;
        }

        string payment;
        cout<<"Confirm Payment(Enter \"CONFIRM\"): ";
        cin>>payment;
        if (payment!="CONFIRM") {
            cout<<"Payment Failed! Booking Cancelled!";
            return;
        }
        e->revenue+=e->OPrice;
        e->ordinaryBooked++;
    }

    Ticket* t = new Ticket;
    t->ticketID = nextTicketID++;
    t->eventID = eid;
    t->name = name;
    t->cnic = cnic;
    if (vip==1) {
        t->vip=true;
    }
    else {
        t->vip=false;
    }
    t->used = false;
    t->next = ticketHead;
    ticketHead = t;

    cout << "Payment Successful. Ticket booked. Ticket ID: " << t->ticketID << endl;
}

void viewPurchasedTickets() {
    string cnic;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your CNIC: ";
    getline(cin, cnic);

    Ticket* t = ticketHead;
    bool found = false;
    while (t) {
        if (t->cnic == cnic) {
            found = true;
            cout << "\nTicket ID: " << t->ticketID << endl;
            cout << "Event ID: " << t->eventID << endl;
            cout << "Name: " << t->name << endl;
            cout << "CNIC: " << t->cnic << endl;
            cout << "VIP: " << (t->vip ? "Yes" : "No") << endl;
        }
        t = t->next;
    }
    if (!found) {
        cout << "No tickets found for the given CNIC.\n";
    }
}

void cancelBooking() {
    int tid;
    cout << "Enter Ticket ID to cancel: ";
    cin >> tid;

    string cnic;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your CNIC: ";
    getline(cin, cnic);

    Ticket* t = ticketHead;
    Ticket* prev = nullptr;

    while (t) {
        if (t->ticketID == tid) {
            if (t->cnic!=cnic) {
                cout << "CNIC does not match. Cannot cancel booking.\n";
                return;
            }

            if (t->used) {
                cout << "Ticket has already been used. Cannot cancel booking.\n";
                return;
            }

            if (t->vip && findTicketInQueue(vipQueue, tid)) {
                cout << "Ticket is in VIP entry queue. Cannot cancel booking.\n";
                return;
            }

            if (t->vip==false && findTicketInQueue(normalQueue, tid)) {
                cout << "Ticket is in normal entry queue. Cannot cancel booking.\n";
                return;
            }

            Event* e = findEvent(t->eventID);
            if (e) {
                if (t->vip) {
                    e->vipBooked--;
                    e->revenue -= e->VIPPrice;
                } else {
                    e->ordinaryBooked--;
                    e->revenue -= e->OPrice;
                }
            }

            if (prev) prev->next = t->next;
            else ticketHead = t->next;

            delete t;
            cout << "Booking cancelled and refund processed.\n";
            return;
        }
        prev = t;
        t = t->next;
    }

    cout << "Ticket ID not found.\n";
}

void checkWaitlistStatus() {
    int tid;
    cout << "Enter Ticket ID to check waitlist status: ";
    cin >> tid;

    Ticket* t = findTicket(tid);
    if (!t) {
        cout << "Ticket not found.\n";
        return;
    }

    if (t->used) {
        cout << "Ticket has already been used.\n";
        return;
    }

    Node* queue = t->vip ? vipQueue : normalQueue;
    Node* curr = queue;
    int position = 1;

    while (curr) {
        if (curr->ticketID == tid) {
            cout << "Your position in the " << (t->vip ? "VIP" : "normal") << " queue is: " << position << endl;
            return;
        }
        position++;
        curr = curr->next;
    }

    cout << "Ticket is not in the entry queue.\n";
}

void viewTicketInfo() {
    int tid;
    cout << "Enter Ticket ID: ";
    cin >> tid;

    Ticket* t = findTicket(tid);
    if (!t) {
        cout << "Ticket not found.\n";
        return;
    }

    cout << "\nTicket ID: " << t->ticketID << endl;
    cout << "Event ID: " << t->eventID << endl;
    cout << "Name: " << t->name << endl;
    cout << "CNIC: " << t->cnic << endl;
    cout << "VIP: " << (t->vip ? "Yes" : "No") << endl;
    cout << "Used: " << (t->used ? "Yes" : "No") << endl;
}

/* ================= BLACKLIST FUNCTIONS ================= */

void addToBlackList(int tID) {
    TicketBlackListNode* n = new TicketBlackListNode();
    n->ticketID = tID;
    n->next = nullptr;
    if (!ticketBlackListHead) {
        ticketBlackListHead = n;
        return;
    }
    else {
        TicketBlackListNode* temp = ticketBlackListHead;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = n;
    }
}

void addToBlackList(string cnic) {
    UserBlackListNode* n = new UserBlackListNode();
    n->cnic = cnic;
    n->next = nullptr;
    if (!userBlackListHead) {
        userBlackListHead = n;
        return;
    }
    else {
        UserBlackListNode* temp = userBlackListHead;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = n;
    }
}

void viewTicketBlackList() {
    if (!ticketBlackListHead) {
        cout << "No fraudulent tickets logged.\n";
        return;
    }
    TicketBlackListNode* temp = ticketBlackListHead;
    cout << "Fraudulent Tickets Log:\n";
    while (temp) {
        cout << "Ticket ID: " << temp->ticketID << endl;
        Ticket* t = findTicket(temp->ticketID);
        if (t) {
            cout << "Associated Event ID: " << t->eventID << endl;
            cout << "Name: " << t->name << endl;
            cout << "CNIC: " << t->cnic << endl;
            cout << "VIP: " << (t->vip ? "Yes" : "No") << endl;
        }
        else {
            cout << "Ticket details not found (possibly deleted).\n";
        }
        temp = temp->next;
    }
}

void viewUserBlackList() {
    if (!userBlackListHead) {
        cout << "No fraudulent users logged.\n";
        return;
    }
    UserBlackListNode* temp = userBlackListHead;
    cout << "Fraudulent Users Log:\n";
    while (temp) {
        cout << "CNIC: " << temp->cnic << endl;
        temp = temp->next;
    }
}

void clearTicketBlackList() {
    if (ticketBlackListHead == nullptr) {
        cout << "Ticket blacklist is already empty.\n";
        return;
    }
    while (ticketBlackListHead) {
        TicketBlackListNode* temp = ticketBlackListHead;
        ticketBlackListHead = ticketBlackListHead->next;
        delete temp;
    }
    cout << "Ticket blacklist cleared.\n";
}

void clearUserBlackList() {
    if (userBlackListHead == nullptr) {
        cout << "User blacklist is already empty.\n";
        return;
    }
    while (userBlackListHead) {
        UserBlackListNode* temp = userBlackListHead;
        userBlackListHead = userBlackListHead->next;
        delete temp;
    }
    cout << "User blacklist cleared.\n";
}

bool InBlackList(int tID) {
    TicketBlackListNode* temp = ticketBlackListHead;
    while (temp) {
        if (temp->ticketID == tID) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

bool InBlackList(string cnic) {
    UserBlackListNode* temp = userBlackListHead;
    while (temp) {
        if (temp->cnic == cnic) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void deleteSpecificTicketFromBlackList() {

    if (ticketBlackListHead == nullptr) {
        cout << "Ticket blacklist is empty.\n";
        return;
    }

    int tID;
    cout << "Enter Ticket ID to remove from blacklist: ";
    cin >> tID;
    TicketBlackListNode* curr = ticketBlackListHead;
    TicketBlackListNode* prev = nullptr;

    while (curr) {
        if (curr->ticketID == tID) {
            if (prev) {
                prev->next = curr->next;
            }
            else {
                ticketBlackListHead = curr->next;
            }
            delete curr;
            cout << "Ticket ID " << tID << " removed from blacklist.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "Ticket ID " << tID << " not found in blacklist.\n";
}

void deleteSpecificUserFromBlackList() {

    if (userBlackListHead == nullptr) {
        cout << "User blacklist is empty.\n";
        return;
    }

    string cnic;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter CNIC to remove from blacklist: ";
    getline(cin, cnic);
    UserBlackListNode* curr = userBlackListHead;
    UserBlackListNode* prev = nullptr;

    while (curr) {
        if (curr->cnic == cnic) {
            if (prev) {
                prev->next = curr->next;
            }
            else {
                userBlackListHead = curr->next;
            }
            delete curr;
            cout << "CNIC " << cnic << " removed from blacklist.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "CNIC " << cnic << " not found in blacklist.\n";
}

/* ================= QUEUE FUNCTIONS ================= */

void enqueue(Node*& head, int tID) {
    Node* n = new Node;
    n->ticketID = tID;
    n->next = nullptr;

    if (!head) {
        head = n;
        return;
    }

    Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
}

int dequeue(Node*& head) {
    if (!head) {
        return -1;
    }
    int tID = head->ticketID;
    Node* temp = head;
    head = head->next;
    delete temp;
    return tID;
}

bool findTicketInQueue(Node* head, int tID) {
    Node* curr = head;
    while (curr) {
        if (curr->ticketID == tID) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

/* ================= ENTRY ================= */

void joinQueue() {
    int tID;
    cout << "Enter Ticket ID: ";
    cin >> tID;

    string cnic;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your CNIC: ";
    getline(cin, cnic);

    Ticket* t = findTicket(tID);

    if (InBlackList(cnic)) {
        cout << "CNIC is blacklisted due to fraud!\n";
        return;
    }

    if (InBlackList(tID)) {
        cout << "Ticket is blacklisted due to fraud!\n";
        return;
    }

    if (!t) {
        cout << "Invalid ticket!\n";
        return;
    }

    if (t->cnic != cnic) {
        cout << "CNIC does not match ticket record!\n";
        return;
    }

    if (!(findEvent(t->eventID))) {
        cout << "Event is not Active!\n";
        return;
    }

    if (t->used) {
        cout << "Ticket already used!\n";
        return;
    }

    if (findTicketInQueue(vipQueue, tID) || findTicketInQueue(normalQueue, tID)) {
        cout << "Ticket already in queue!\n";
        return;
    }

    if (t->vip)
        enqueue(vipQueue, tID);
    else
        enqueue(normalQueue, tID);

    cout << "Added to entry queue!\n";
}

void processEntry() {
    int tID = -1;

    if (vipQueue)
        tID = dequeue(vipQueue);
    else if (normalQueue)
        tID = dequeue(normalQueue);
    else {
        cout << "No attendees waiting.\n";
        return;
    }

    Ticket* t = findTicket(tID);
    if (!t) {
        cout << "Fraud detected.\n";
        addToBlackList(tID);
        return;
    }

    if (t->used) {
        cout << "Fraud detected! Used Already!\n";
        addToBlackList(tID);
        addToBlackList(t->cnic);
        return;
    }

    t->used = true;

    Node* in = new Node;
    in->ticketID = tID;
    in->next = insideList;
    insideList = in;

    Node* u = new Node;
    u->ticketID = tID;
    u->next = undoList;
    undoList = u;

    cout << "Entry allowed for ticket " << tID << endl<<"Status: "<<(t->vip ? "VIP" : "Ordinary")<<endl;
}

/* ================= UNDO ================= */

void undoLastEntry() {
    if (!undoList) {
        cout << "Nothing to undo.\n";
        return;
    }

    int tid = undoList->ticketID;
    Node* u = undoList;
    undoList = undoList->next;
    delete u;

    Ticket* t = findTicket(tid);
    if (t) {
        t->used = false;
    }

    Node* curr = insideList;
    Node* prev = nullptr;

    while (curr) {
        if (curr->ticketID == tid) {
            if (prev) {
                prev->next = curr->next;
            }
            else {
                insideList = curr->next;
            }
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    cout << "Last entry undone.\n";
}

void undoSpecificEntry() {

    if (!undoList) {
        cout << "Nothing to undo.\n";
        return;
    }

    int tid;
    cout << "Enter Ticket ID to undo: ";
    cin >> tid;

    Node* prevU = nullptr;
    Node* currU = undoList;

    while (currU) {
        if (currU->ticketID == tid) {
            if (prevU) {
                prevU->next = currU->next;
            }
            else {
                undoList = currU->next;
            }
            delete currU;

            Ticket* t = findTicket(tid);
            if (t) {
                t->used = false;
            }

            Node* curr = insideList;
            Node* prev = nullptr;

            while (curr) {
                if (curr->ticketID == tid) {
                    if (prev) {
                        prev->next = curr->next;
                    }
                    else {
                        insideList = curr->next;
                    }
                    delete curr;
                    break;
                }
                prev = curr;
                curr = curr->next;
            }

            cout << "Entry for ticket " << tid << " undone.\n";
            return;
        }
        prevU = currU;
        currU = currU->next;
    }

    cout << "Ticket ID not found in undo list.\n";
}

void undoAllEntries() {

    if (!undoList) {
        cout << "Nothing to undo.\n";
        return;
    }

    while (undoList) {
        int tid = undoList->ticketID;
        Node* u = undoList;
        undoList = undoList->next;
        delete u;

        Ticket* t = findTicket(tid);
        if (t) {
            t->used = false;
        }
    }

    while (insideList) {
        Node* curr = insideList;
        insideList = insideList->next;
        delete curr;
    }

    cout << "All entries undone.\n";
}

void deleteAllTicketsByEvent_Admin() {
    int eid;
    cout << "Enter Event ID to delete tickets: ";
    cin >> eid;

    Ticket* curr = ticketHead;
    Ticket* prev = nullptr;

    if (!(findEvent(eid))) {
        cout<<"Event Not Found! Cannot Delete Tickets!";
        return;
    }

    while (curr) {
        if (curr->eventID == eid) {

            if (InBlackList(curr->ticketID)) {
                cout << "Cannot delete ticket ID " << curr->ticketID << " as it is blacklisted.\n";
                prev = curr;
                curr = curr->next;
                continue;
            }

            if (prev) {
                prev->next = curr->next;
            }
            else {
                ticketHead = curr->next;
            }
            Ticket* temp = curr;
            curr = curr->next;
            delete temp;
        }
        else {
            prev = curr;
            curr = curr->next;
        }
    }

    cout << "All tickets for event " << eid << " deleted.\n";
}

void deleteAllTicketsByEvent(int eID) {

    Ticket* curr = ticketHead;
    Ticket* prev = nullptr;

    if (!findEvent(eID)) {
        cout<<"Event is not Active. No Tickets to Delete!";
        return;
    }

    while (curr) {
        if (curr->eventID == eID) {

            if (InBlackList(curr->ticketID)) {
                cout << "Cannot delete ticket ID " << curr->ticketID << " as it is blacklisted.\n";
                prev = curr;
                curr = curr->next;
                continue;
            }

            if (prev) {
                prev->next = curr->next;
            }
            else {
                ticketHead = curr->next;
            }
            Ticket* temp = curr;
            curr = curr->next;
            delete temp;
        }
        else {
            prev = curr;
            curr = curr->next;
        }
    }

    cout << "All tickets for event " << eID << " deleted.\n";
}

/* ================= EXIT ================= */

void exitEvent() {
    int tid;
    cout << "Ticket ID: ";
    cin >> tid;

    string cnic;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your CNIC: ";
    getline(cin, cnic);

    if (findTicket(tid) == nullptr) {
        cout << "Invalid ticket!\n";
        return;
    }

    if (findTicket(tid)->cnic != cnic) {
        cout << "CNIC does not match ticket record!\n";
        return;
    }

    if ( findTicket(tid)->used == false ) {
        cout << "Ticket has not been used for entry!\n";
        return;
    }

    if (findTicketInQueue(vipQueue, tid) || findTicketInQueue(normalQueue, tid)) {
        cout << "Ticket is still in entry queue!\n";
        return;
    }

    Node* curr = insideList;
    Node* prev = nullptr;

    while (curr) {
        if (curr->ticketID == tid) {
            if (prev) {
                prev->next = curr->next;
            }
            else {
                insideList = curr->next;
            }
            delete curr;
            cout << "Exit successful.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }

    cout << "Ticket not found inside.\n";
}

/* ================= UTILITY FUNCTIONS ================= */

void viewHeadcountByEvent() {
    int eid;
    cout << "Enter Event ID: ";
    cin >> eid;

    if (!findEvent(eid)) {
        cout << "Event is not Active!\n";
        return;
    }

    int count = 0;
    Node* curr = insideList;
    while (curr) {
        Ticket* t = findTicket(curr->ticketID);
        if (t && t->eventID == eid) {
            count++;
        }
        curr = curr->next;
    }

    cout << "Current headcount for event " << eid << ": " << count << endl;
}

void addFeedback() {
    int eid;
    cout << "Enter Event ID: ";
    cin >> eid;
    cin.ignore();

    Event* temp=findEvent(eid);
    if (temp){
        cout<<"Feedback allowed only after event is archived.";
        return;
    }
    else {
        Event* temp2=archiveEventHead;
        while (temp2!=nullptr) {
            if (temp2->eventID==eid) {
                break;
            }
            temp2=temp2->next;
        }
        if (temp2==nullptr) {
            cout<<"Event Not Found!";
            return;
        }
        else {
            int rating;
            cout<<"Enter Event Rating (1-5): ";
            while (!(cin >> rating) || !(rating>= 1 && rating<=5)) {
                cout << "Invalid Input! Please enter a Valid Rating: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<"Enter Your Feedback: ";
            string feedback;
            getline(cin,feedback);

            Feedback* n=new Feedback();
            n->eventID=eid;
            n->rating=rating;
            n->comments=feedback;
            n->next=nullptr;

            if (!feedbackHead) {
                feedbackHead=n;
            }
            else {
                Feedback* temp=feedbackHead;
                while (temp->next) {
                    temp=temp->next;
                }
                temp->next=n;
            }
            cout<<"Feedback Submitted! Thank You!";
        }
    }

}

void showfeedbackByEventID() {
    int eid;
    cout<<"Enter Event ID to view Feedback: ";
    cin>>eid;

    Feedback* temp=feedbackHead;
    int check=-1;
    while (temp!=nullptr) {
        if (temp->eventID==eid) {
            check=0;
            cout<<"\n==============================================";
            cout<<"\nEvent ID: "<<temp->eventID<<endl;
            cout<<"Rating: "<<temp->rating<<endl;
            cout<<"Comments: "<<temp->comments<<endl;
        }
        temp=temp->next;
    }
    if (check==-1) {
        cout<<"No Feedback Found for Given Event ID!";
    }
}


/* ================= MENUS ================= */

//===================Customer Console======================

void eventDiscoveryMenu();
void myBookingMenu();
void venueInfoMenu();


void customerMenu() {
    int ch;
    do {
        cout << "\n\n==============================";
        cout << "\n      CUSTOMER PORTAL";
        cout << "\n==============================";
        cout << "\n1. Find Events";
        cout << "\n2. Manage My Bookings";
        cout << "\n3. Join Queue for Entry";
        cout << "\n4. Exit Event";
        cout << "\n5. Give Feedback";
        cout << "\n0. Return to Main Screen";
        cout << "\n\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                eventDiscoveryMenu();
                break;
            case 2:
                myBookingMenu();
                break;
            case 3:
                joinQueue();
                break;
            case 4:
                exitEvent();
                break;
            case 5:
                addFeedback();
                break;
            case 0:
                cout << "Logging out...";
                break;
            default:
                cout << "Invalid Choice.";
        }
    } while (ch != 0);
}

void eventDiscoveryMenu() {
    int ch;
    do {
        cout << "\n\n=== BROWSE EVENTS ==="
             << "\n1. View All Upcoming Events"
             << "\n2. Search Event by Name"
             << "\n3. Filter by Category (Sports/Music)"
             << "\n4. Sort by Price (Low to High)"
             << "\n0. Back"
             << "\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1:
                viewActiveEventsMember();
                break;
            case 2:
                searchEventByName();
                break;
            case 3:
                filterByCategory();
                break;
            case 4:
                filterByPrice();
                break;
            case 0:
                break;
            default:
                cout << "Invalid Choice.";
        }
    } while (ch != 0);
}

void myBookingMenu() {
    int ch;
    do {
        cout << "\n\n=== MY TICKETS & WALLET ==="
             << "\n1. Book a Ticket"
             << "\n2. View My Purchased Tickets"
             << "\n3. Cancel Booking (Refund)"
             << "\n4. Check Waitlist Status"
             << "\n0. Back"
             << "\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1:
                bookTicket();
                break;
            case 2:
                viewPurchasedTickets();
                break;
            case 3:
                cancelBooking();
                break;
            case 4:
                checkWaitlistStatus();
                break;
            case 0:
                break;
            default:
                cout << "Invalid Choice.";
        }
    } while (ch != 0);
}

//================Admin Console====================

void eventManagementMenu();
void gateControlMenu();
void ticketingMenu();
void utilitiesMenu();

void adminMenu() {
    int ch;
    do {
        cout << "\n\n==============================";
        cout << "\n   EVENT SYSTEM DASHBOARD";
        cout << "\n==============================";
        cout << "\n1. Event Management (Create/Delete)";
        cout << "\n2. Ticketing System (Sales/Info)";
        cout << "\n3. Gate Control (Entry/Fraud/Count)";
        cout << "\n4. Utilities (Undo Operations)";
        cout << "\n0. Exit";
        cout << "\n\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                eventManagementMenu();
                break;
            case 2:
                ticketingMenu();
                break;
            case 3:
                gateControlMenu();
                break;
            case 4:
                utilitiesMenu();
                break;
            case 0:
                cout << "Exiting System...";
                break;
            default:
                cout << "Invalid Choice. Try again.";
        }
    } while (ch != 0);
}

void viewEvents();

void eventManagementMenu() {
    int ch;
    do {
        cout << "\n\n=== EVENT MANAGEMENT MODULE ==="
             << "\n1. Create New Event"
             << "\n2. View Upcoming Events"
             << "\n3. View Past/Archived Events"
             << "\n4. Delete Event"
             << "\n5. Show Feedback by Event ID"
             << "\n0. Back to Main Menu"
             << "\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                createEvent();
                break;
            case 2:
                viewActiveEventsAdmin();
                break;
            case 3:
                viewArchivedEvents();
                break;
            case 4:
                archiveEvent();
                break;
            case 5:
                showfeedbackByEventID();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice.";
        }
    } while (ch != 0);
}

void ticketingMenu() {
    int ch;
    do {
        cout << "\n\n=== TICKETING & BOOKING MODULE ==="
             << "\n1. Book New Ticket"
             << "\n2. View Tickets By Event"
             << "\n3. View Ticket Information"
             << "\n4. Refund/Cancel Ticket"
             << "\n5. Delete All Tickets By Event"
             << "\n0. Back to Main Menu"
             << "\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                bookTicket();
                break;
            case 2:
                cout<< "\n1. View All Tickets By Event"
                    << "\n2. View VIP Tickets By Event"
                    << "\n3. View Ordinary Tickets By Event"
                    << "\n0. Back to Ticketing Menu"
                    << "\nChoice: ";
                int subCh;
                cin >> subCh;
                switch (subCh) {
                    case 1:
                        viewTicketsByEvent();
                        break;
                    case 2:
                        viewVIPTicketsByEvent();
                        break;
                    case 3:
                        viewOrdinaryTicketsByEvent();
                        break;
                    case 0:
                        break;
                    default:
                        cout << "Invalid choice.";
                }
                break;
            case 3:
                viewTicketInfo();
                break;
            case 4:
                cancelBooking();
                break;
            case 5:
                deleteAllTicketsByEvent_Admin();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice.";
        }
    } while (ch != 0);
}

void gateControlMenu() {
    int ch;
    do {
        cout << "\n\n=== GATE CONTROL & SECURITY MODULE ==="
                "\n1. Process Entry"
                "\n2. View Live Headcount"
                "\n3. View Fraudulent Tickets Log"
                "\n4. View Fraudulent Users Log"
                "\n5. Clear Ticket Fraud Logs"
                "\n6. Clear User Fraud Logs"
                "\n7. Clear Specific User Fraud Log"
                "\n8. Clear Specific Ticket Fraud Log"
                "\n0. Back to Main Menu"
                "\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                processEntry();
                break;
            case 2:
                viewHeadcountByEvent();
                break;
            case 3:
                viewTicketBlackList();
                break;
            case 4:
                viewUserBlackList();
                break;
            case 5:
                clearTicketBlackList();
                break;
            case 6:
                clearUserBlackList();
                break;
            case 7:
                deleteSpecificUserFromBlackList();
                break;
            case 8:
                deleteSpecificTicketFromBlackList();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice.";
        }
    } while (ch != 0);
}

void utilitiesMenu() {
    int ch;
    do {
        cout << "\n\n=== SYSTEM UTILITIES (UNDO) ==="
             << "\n1. Undo Last Entry"
             << "\n2. Undo Specific Entry"
             << "\n3. Undo All (Reset)"
             << "\n0. Back to Main Menu"
             << "\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                undoLastEntry();
                break;
            case 2:
                undoSpecificEntry();
                break;
            case 3:
                undoAllEntries();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice.";
        }
    } while (ch != 0);
}


/* ================= MAIN ================= */

int main() {
    int ch;
    do {
        cout << "\n\n1.Customer Console\n2.Admin Console\n0.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) customerMenu();
        if (ch == 2) adminMenu();
    } while (ch);

    return 0;
}
