#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <stdexcept>
using namespace std;

// Class for storing event details
class Event {
public:
    int id, capacity, minYear;
    string name, category, date, time, venue;

    void display() {
        cout << "\nEvent ID: " << id
             << "\nName: " << name
             << "\nCategory: " << category
             << "\nDate: " << date
             << "\nTime: " << time
             << "\nVenue: " << venue
             << "\nCapacity: " << capacity
             << "\nMinimum College Year: " << minYear
             << "\n";
    }
};

// Class for storing participant details
class Participant {
public:
    int id, year;
    string name;
};

// Class for storing registration details
class Registration {
public:
    int participantId, eventId;
    string status, team;
    bool attendance, certificate;
};

// Main management class
class Eventora {
private:
    vector<Event> events;
    vector<Participant> participants;
    vector<Registration> registrations;

    string readText(string message) {
        string value;
        cout << message;
        getline(cin, value);

        if (value.empty() || value.find('|') != string::npos)
            throw runtime_error("Invalid or empty input.");

        return value;
    }

    int readNumber(string message, int low, int high) {
        string input;
        cout << message;
        getline(cin, input);

        stringstream ss(input);
        int value;
        char extra;

        if (!(ss >> value) || (ss >> extra) ||
            value < low || value > high)
            throw runtime_error("Enter a valid Number.");

        return value;
    }

    int eventIndex(int id) {
        for (int i = 0; i < (int)events.size(); i++)
            if (events[i].id == id)
                return i;
        return -1;
    }

    int participantIndex(int id) {
        for (int i = 0; i < (int)participants.size(); i++)
            if (participants[i].id == id)
                return i;
        return -1;
    }

    int registrationIndex(int pid, int eid) {
        for (int i = 0; i < (int)registrations.size(); i++)
            if (registrations[i].participantId == pid &&
                registrations[i].eventId == eid)
                return i;
        return -1;
    }

    int registeredCount(int eid) {
        int count = 0;

        for (const auto &r : registrations)
            if (r.eventId == eid &&
                (r.status == "Registered" ||
                 r.status == "Attended"))
                count++;

        return count;
    }

    // Save all records in text files
    void saveData() {
        ofstream ef("events.txt");
        ofstream pf("participants.txt");
        ofstream rf("registrations.txt");

        if (!ef || !pf || !rf)
            throw runtime_error("Unable to save files.");

        for (const auto &e : events)
            ef << e.id << '|' << e.name << '|'
               << e.category << '|' << e.date << '|'
               << e.time << '|' << e.venue << '|'
               << e.capacity << '|' << e.minYear << '\n';

        for (const auto &p : participants)
            pf << p.id << '|' << p.name << '|'
               << p.year << '\n';

        for (const auto &r : registrations)
            rf << r.participantId << '|' << r.eventId << '|'
               << r.status << '|' << r.team << '|'
               << r.attendance << '|' << r.certificate << '\n';
    }

    // Load previously saved records
    void loadData() {
        string line, part;
        vector<string> fields;

        ifstream ef("events.txt");

        while (getline(ef, line)) {
            stringstream ss(line);
            fields.clear();

            while (getline(ss, part, '|'))
                fields.push_back(part);

            if (fields.size() != 8)
                continue;

            try {
                Event e;
                e.id = stoi(fields[0]);
                e.name = fields[1];
                e.category = fields[2];
                e.date = fields[3];
                e.time = fields[4];
                e.venue = fields[5];
                e.capacity = stoi(fields[6]);
                e.minYear = stoi(fields[7]);
                events.push_back(e);
            } catch (...) {}
        }

        ifstream pf("participants.txt");

        while (getline(pf, line)) {
            stringstream ss(line);
            fields.clear();

            while (getline(ss, part, '|'))
                fields.push_back(part);

            if (fields.size() != 3)
                continue;

            try {
                Participant p;
                p.id = stoi(fields[0]);
                p.name = fields[1];
                p.year = stoi(fields[2]);
                participants.push_back(p);
            } catch (...) {}
        }

        ifstream rf("registrations.txt");

        while (getline(rf, line)) {
            stringstream ss(line);
            fields.clear();

            while (getline(ss, part, '|'))
                fields.push_back(part);

            if (fields.size() != 6)
                continue;

            try {
                Registration r;
                r.participantId = stoi(fields[0]);
                r.eventId = stoi(fields[1]);
                r.status = fields[2];
                r.team = fields[3];
                r.attendance = (fields[4] == "1");
                r.certificate = (fields[5] == "1");
                registrations.push_back(r);
            } catch (...) {}
        }
    }

    void createEvent() {
        Event e;
        int maxId = 0;

        for (const auto &x : events)
            maxId = max(maxId, x.id);

        e.id = maxId + 1;
        e.name = readText("Event name: ");
        e.category = readText("Category: ");
        e.date = readText("Date (YYYY-MM-DD): ");
        e.time = readText("Start time (HH:MM): ");
        e.venue = readText("Venue: ");
        e.capacity = readNumber("Capacity: ", 1, 10000);
        e.minYear = readNumber("Minimum college year (1-4): ", 1, 4);

        events.push_back(e);
        saveData();

        cout << "Event created. Event ID: " << e.id << "\n";
    }

    void viewEvents() {
        if (events.empty()) {
            cout << "No events available.\n";
            return;
        }

        for (auto &e : events) {
            e.display();
            cout << "Registered: " << registeredCount(e.id)
                 << "\nWaiting: ";

            int waiting = 0;
            for (const auto &r : registrations)
                if (r.eventId == e.id &&
                    r.status == "Waitlisted")
                    waiting++;

            cout << waiting << "\n";
        }
    }

    void searchEvent() {
        string name = readText("Enter event name to search: ");
        bool found = false;

        for (auto &e : events) {
            if (e.name.find(name) != string::npos) {
                e.display();
                found = true;
            }
        }

        if (!found)
            cout << "Event not found.\n";
    }

    void sortEvents() {
        // Dates must use YYYY-MM-DD format
        sort(events.begin(), events.end(),
             [](const Event &a, const Event &b) {
                 if (a.date != b.date)
                     return a.date < b.date;
                 return a.time < b.time;
             });

        cout << "Events sorted by date and time.\n";
        viewEvents();
    }

    void registerParticipant() {
        int eid = readNumber("Event ID: ", 1, 1000000000);
        int ei = eventIndex(eid);

        if (ei == -1)
            throw runtime_error("Event not found.");

        int pid = readNumber("Participant ID: ", 1, 1000000000);
        int pi = participantIndex(pid);

        if (pi == -1) {
            Participant p;
            p.id = pid;
            p.name = readText("Participant name: ");
            p.year = readNumber("College year (1-4): ", 1, 4);
            participants.push_back(p);
            pi = (int)participants.size() - 1;
        }

        if (registrationIndex(pid, eid) != -1)
            throw runtime_error("Already registered or waitlisted.");

        if (participants[pi].year < events[ei].minYear)
            throw runtime_error("Participant is not eligible.");

        for (const auto &r : registrations) {
            if (r.participantId != pid ||
                (r.status != "Registered" &&
                 r.status != "Attended"))
                continue;

            int other = eventIndex(r.eventId);

            if (other != -1 &&
                events[other].date == events[ei].date &&
                events[other].time == events[ei].time)
                throw runtime_error("Schedule conflict detected.");
        }

        Registration r;
        r.participantId = pid;
        r.eventId = eid;
        r.team = "";
        r.attendance = false;
        r.certificate = false;

        if (registeredCount(eid) < events[ei].capacity) {
            r.status = "Registered";
            cout << "Registration successful.\n";
        } else {
            r.status = "Waitlisted";
            cout << "Event full. Participant added to waitlist.\n";
        }

        registrations.push_back(r);
        saveData();
    }

    void viewRegistrations() {
        if (registrations.empty()) {
            cout << "No registrations found.\n";
            return;
        }

        for (const auto &r : registrations) {
            int pi = participantIndex(r.participantId);
            int ei = eventIndex(r.eventId);

            cout << "\nParticipant ID: " << r.participantId
                 << "\nParticipant: "
                 << (pi == -1 ? "Unknown" : participants[pi].name)
                 << "\nEvent: "
                 << (ei == -1 ? "Unknown" : events[ei].name)
                 << "\nStatus: " << r.status
                 << "\nTeam: "
                 << (r.team.empty() ? "Not assigned" : r.team)
                 << "\nAttendance: "
                 << (r.attendance ? "Present" : "Not marked")
                 << "\nCertificate: "
                 << (r.certificate ? "Issued" : "Not issued")
                 << "\n";
        }
    }

    void createTeam() {
        int eid = readNumber("Event ID: ", 1, 1000000000);

        if (eventIndex(eid) == -1)
            throw runtime_error("Event not found.");

        string teamName = readText("Team name: ");
        int count = readNumber("Number of team members: ", 1, 50);

        vector<int> selected;

        for (int i = 0; i < count; i++) {
            int pid = readNumber("Participant ID: ", 1, 1000000000);
            int ri = registrationIndex(pid, eid);

            if (ri == -1 ||
                (registrations[ri].status != "Registered" &&
                 registrations[ri].status != "Attended"))
                throw runtime_error("Member is not registered.");

            if (!registrations[ri].team.empty())
                throw runtime_error("Member already has a team.");

            if (find(selected.begin(), selected.end(), ri) != selected.end())
                throw runtime_error("Duplicate team member.");

            selected.push_back(ri);
        }

        for (int ri : selected)
            registrations[ri].team = teamName;

        saveData();
        cout << "Team created successfully.\n";
    }

    void markAttendance() {
        int eid = readNumber("Event ID: ", 1, 1000000000);
        int pid = readNumber("Participant ID: ", 1, 1000000000);
        int ri = registrationIndex(pid, eid);

        if (ri == -1 ||
            (registrations[ri].status != "Registered" &&
             registrations[ri].status != "Attended"))
            throw runtime_error("Active registration not found.");

        registrations[ri].attendance = true;
        registrations[ri].status = "Attended";

        // Promote the first waitlisted participant if a seat is free
        int ei = eventIndex(eid);

        if (ei != -1 && registeredCount(eid) < events[ei].capacity) {
            for (auto &r : registrations) {
                if (r.eventId == eid && r.status == "Waitlisted") {
                    r.status = "Registered";
                    cout << "First waitlisted participant promoted.\n";
                    break;
                }
            }
        }

        saveData();
        cout << "Attendance marked successfully.\n";
    }

    void issueCertificate() {
        int eid = readNumber("Event ID: ", 1, 1000000000);
        int pid = readNumber("Participant ID: ", 1, 1000000000);
        int ri = registrationIndex(pid, eid);

        if (ri == -1)
            throw runtime_error("Registration not found.");

        if (!registrations[ri].attendance)
            throw runtime_error("Participant must be present.");

        registrations[ri].certificate = true;
        saveData();

        cout << "Certificate record issued.\n";
    }

    void eventReport() {
        int eid = readNumber("Event ID: ", 1, 1000000000);
        int ei = eventIndex(eid);

        if (ei == -1)
            throw runtime_error("Event not found.");

        int total = 0, waiting = 0, present = 0, certificates = 0;

        for (const auto &r : registrations) {
            if (r.eventId != eid)
                continue;

            if (r.status == "Registered" || r.status == "Attended")
                total++;

            if (r.status == "Waitlisted")
                waiting++;

            if (r.attendance)
                present++;

            if (r.certificate)
                certificates++;
        }

        double percentage = total == 0 ? 0.0 : present * 100.0 / total;

        cout << "\n===== EVENT REPORT =====\n";
        cout << "Event: " << events[ei].name
             << "\nRegistered: " << total
             << "\nWaitlisted: " << waiting
             << "\nPresent: " << present
             << "\nCertificates: " << certificates
             << "\nAttendance: " << percentage << "%\n";
    }

public:
    Eventora() {
        loadData();
    }

    void run() {
        int choice;

        do {
            cout << "\n======= EVENTORA =======\n"
                 << "1. Create Event\n"
                 << "2. View Events\n"
                 << "3. Search Event\n"
                 << "4. Register Participant\n"
                 << "5. View Registrations\n"
                 << "6. Create Team\n"
                 << "7. Mark Attendance\n"
                 << "8. Issue Certificate Record\n"
                 << "9. Event Report\n"
                 << "10. Sort Events\n"
                 << "0. Save and Exit\n"
                 << "Enter choice: ";

            try {
                choice = readNumber(" ", 0, 10);

                switch (choice) {
                    case 1: createEvent(); break;
                    case 2: viewEvents(); break;
                    case 3: searchEvent(); break;
                    case 4: registerParticipant(); break;
                    case 5: viewRegistrations(); break;
                    case 6: createTeam(); break;
                    case 7: markAttendance(); break;
                    case 8: issueCertificate(); break;
                    case 9: eventReport(); break;
                    case 10: sortEvents(); break;
                    case 0:
                        saveData();
                        cout << "Data saved. Goodbye!\n";
                        break;
                }
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
                choice = -1;
            }
        } while (choice != 0);
    }
};

int main() {
    try {
        Eventora system;
        system.run();
    } catch (const exception &e) {
        cout << "System error: " << e.what() << "\n";
    }

    return 0;
}