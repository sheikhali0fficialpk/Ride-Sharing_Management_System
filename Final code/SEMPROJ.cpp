#include <iostream> // For input and output
#include <string> // For string operations
#include <vector> // For dynamic arrays
#include <unordered_map> // For fast lookup tables
#include <fstream> // For file operations
#include <sstream> // For string parsing
#include <iomanip> // For output formatting
#include <algorithm> // For sorting and searching
#include <chrono> // For timing
#include <random> // For random numbers
using namespace std;
using namespace std::chrono;

// Class to store driver information
class Driver {
public:
    string id;
    string name;
    string contact;
    bool available;      // true = free, false = busy
    double rating;       // average rating from 1 to 5
    int totalRides;      // number of rides done
    double totalEarnings; // total money earned

    // Create a new driver
    Driver(string id = "", string name = "", string contact = "", double rating = 0.0)
    : id(id), name(name), contact(contact), available(true), rating(rating),
      totalRides(0), totalEarnings(0.0) {}

    // Update driver's rating when new rating is given
    void updateRating(double newRating) {
        if (newRating < 1.0 || newRating > 5.0) return;
        totalRides++;
        rating = ((rating * (totalRides - 1)) + newRating) / totalRides;
    }
};

// Class to store rider information
class Rider {
public:
    string id;
    string name;
    string contact;
    int totalBookings;   // number of rides booked

    // Create a new rider
    Rider(string id = "", string name = "", string contact = "")
    : id(id), name(name), contact(contact), totalBookings(0) {}
};

// Class to store ride information
class Ride {
public:
    string rideId;       // unique ID like "RIDE1001"
    string riderId;      // ID of the rider
    string driverId;     // ID of the driver
    double distance;     // trip distance in km
    double fare;         // total fare in dollars
    string status;       // "Pending", "Assigned", "Completed", "Cancelled"
    string timestamp;    // time when ride was requested

    // Create a new ride
    Ride(string rideId = "", string riderId = "", string driverId = "",
         double dist = 0.0, double f = 0.0, string ts = "")
    : rideId(rideId), riderId(riderId), driverId(driverId),
      distance(dist), fare(f), status("Pending"), timestamp(ts) {}
};

// Class to manage all drivers
class DriverManager {
private:
    vector<Driver> driverList;                     // List of all drivers
    unordered_map<string, int> idToIndex;          // Map from ID to position in list

    // Update the ID-to-index map after changes
    void rebuildIndex() {
        idToIndex.clear();
        for (int i = 0; i < driverList.size(); i++) {
            idToIndex[driverList[i].id] = i;
        }
    }

public:
    // Add a new driver
    void addDriver(const Driver& d) {
        driverList.push_back(d);
        rebuildIndex();
    }

    // Check if driver exists by ID
    bool hasDriver(const string& id) const {
        return idToIndex.count(id);
    }

    // Get driver by ID
    Driver getDriver(const string& id) const {
        auto it = idToIndex.find(id);
        if (it != idToIndex.end()) {
            return driverList[it->second];
        }
        return Driver(); // Empty driver if not found
    }

    // Get list of all drivers
    const vector<Driver>& getDriverList() const {
        return driverList;
    }

    // Save all drivers to CSV file
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Warning: Could not open " << filename << " for writing." << endl;
            return;
        }
        // Write header line
        file << "ID,Name,Contact,Rating" << endl;
        for (const auto& d : driverList) {
            file << d.id << "," << d.name << "," << d.contact << "," << d.rating << endl;
        }
        file.close();
    }

    // Load drivers from CSV file
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        driverList.clear();
        if (!file.is_open()) return;
        string line;
        bool first = true;
        while (getline(file, line)) {
            if (line.empty()) continue;
            if (first) {
                first = false;
                continue; // Skip header line
            }
            stringstream ss(line);
            string id, name, contact, ratingStr;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, contact, ',');
            getline(ss, ratingStr, ',');
            if (id.empty()) continue;
            double rating = 0.0;
            try {
                if (!ratingStr.empty()) rating = stod(ratingStr);
            } catch (...) {}
            driverList.push_back(Driver(id, name, contact, rating));
        }
        file.close();
        rebuildIndex();
    }

    // Update driver information
    void setDriver(const string& id, const Driver& d) {
        auto it = idToIndex.find(id);
        if (it != idToIndex.end()) {
            driverList[it->second] = d;
        }
    }

    // Sort drivers by name (A to Z)
    void sortByName() {
        sort(driverList.begin(), driverList.end(), [](const Driver& a, const Driver& b) {
            return a.name < b.name;
        });
        rebuildIndex();
    }

    // Sort drivers by rating (highest first)
    void sortByRating() {
        sort(driverList.begin(), driverList.end(), [](const Driver& a, const Driver& b) {
            if (a.rating != b.rating) return a.rating > b.rating;
            return a.id < b.id;
        });
        rebuildIndex();
    }
};

// Class to manage all riders
class RiderManager {
private:
    unordered_map<string, Rider> riders;    // Map of rider ID to rider object

public:
        // Check if rider exists by ID
    bool hasRider(const string& id) const { return riders.count(id); }

        // Get rider by ID
    Rider getRider(const string& id) const {
        auto it = riders.find(id);
        return (it != riders.end()) ? it->second : Rider();
    }

        // Add a new rider
    void addRider(const Rider& r) { riders[r.id] = r; }

        // Get list of all riders
    vector<Rider> getAllRiders() const {
        vector<Rider> list;
        for (const auto& p : riders) list.push_back(p.second);
        return list;
    }
    
    // Save all riders to CSV file
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Warning: Could not open " << filename << " for writing." << endl;
            return;
        }
        // Write header line
        file << "ID,Name,Contact" << endl;
        for (const auto& p : riders) {
            const Rider& r = p.second;
            file << r.id << "," << r.name << "," << r.contact << endl;
        }
        file.close();
    }

    // Load riders from CSV file
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) return;
        string line;
        bool first = true;
        while (getline(file, line)) {
            if (line.empty()) continue;
            if (first) {
                first = false;
                continue; // Skip header line
            }
            stringstream ss(line);
            string id, name, contact;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, contact, ',');
            if (id.empty()) continue;
            addRider(Rider(id, name, contact));
        }
        file.close();
    }

    // Update rider information
    void setRider(const string& id, const Rider& r) { riders[id] = r; }

    // Get internal rider map
    const unordered_map<string, Rider>& getMap() const { return riders; }
};

// Class to manage all rides
class RideManager {
private:
    unordered_map<string, Ride> activeRides;      // Map of active rides
    unordered_map<string, Ride> cancelledRides;   // Map of cancelled rides

public:
    // Check if ride exists (active or cancelled)
    bool hasRide(const string& rideId) const {
        return activeRides.count(rideId) || cancelledRides.count(rideId);
    }
    
    // Add a new active ride
    void addRide(const Ride& ride) {
        if (!hasRide(ride.rideId)) {
            activeRides[ride.rideId] = ride;
        }
    }

    // Add a cancelled ride
    void addCancelledRide(const Ride& ride) {
        if (!hasRide(ride.rideId)) {
            cancelledRides[ride.rideId] = ride;
        }
    }

    
    // Get ride by ID
    Ride getRide(const string& rideId) const {
        auto it = activeRides.find(rideId);
        if (it != activeRides.end()) return it->second;
        auto it2 = cancelledRides.find(rideId);
        if (it2 != cancelledRides.end()) return it2->second;
        return Ride(); // Empty ride if not found
    }

    // Update or add a ride
    void setRide(const string& rideId, const Ride& r) {
        if (!hasRide(rideId)) {
            activeRides[rideId] = r;
        } else {
            // Update in correct map
            if (activeRides.count(rideId)) {
                activeRides[rideId] = r;
            } else {
                cancelledRides[rideId] = r;
            }
        }
    }

    // Get all active rides
    vector<Ride> getAllActiveRides() const {
        vector<Ride> result;
        for (const auto& p : activeRides) result.push_back(p.second);
        return result;
    }

    // Get rides by status (like "Completed")
    vector<Ride> getRidesByStatus(const string& status) const {
        vector<Ride> result;
        for (const auto& p : activeRides)
            if (p.second.status == status) result.push_back(p.second);
        return result;
    }

    // Get all rides for a specific rider
    vector<Ride> getRidesByRider(const string& riderId) const {
        vector<Ride> result;
        for (const auto& p : activeRides)
            if (p.second.riderId == riderId) result.push_back(p.second);
        for (const auto& p : cancelledRides)
            if (p.second.riderId == riderId) result.push_back(p.second);
        return result;
    }

    // Cancel a ride (only if pending or assigned)
    bool cancelRide(const string& rideId) {
        auto it = activeRides.find(rideId);
        if (it == activeRides.end()) return false;
        Ride r = it->second;
        if (r.status != "Pending" && r.status != "Assigned") return false;
        r.status = "Cancelled";
        cancelledRides[rideId] = r;
        activeRides.erase(rideId);
        return true;
    }

    // Get total earnings for a driver
    double getEarningsByDriver(const string& driverId) const {
        double total = 0.0;
        for (const auto& p : activeRides)
            if (p.second.driverId == driverId && p.second.status == "Completed")
                total += p.second.fare;
        return total;
    }

    // Save active rides to file
    void saveRidesToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Warning: Could not open " << filename << " for writing." << endl;
            return;
        }
        // Write header line
        file << "RideID,RiderID,DriverID,Distance,Fare,Status,Timestamp" << endl;
        for (const auto& p : activeRides) {
            const Ride& r = p.second;
            file << r.rideId << "," << r.riderId << "," << r.driverId << ","
                 << r.distance << "," << r.fare << "," << r.status << "," << r.timestamp << endl;
        }
        file.close();
    }

    // Save cancelled rides to file
    void saveCancelledRidesToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Warning: Could not open " << filename << " for writing." << endl;
            return;
        }
        // Write header line
        file << "RideID,RiderID,DriverID,Distance,Fare,Status,Timestamp" << endl;
        for (const auto& p : cancelledRides) {
            const Ride& r = p.second;
            file << r.rideId << "," << r.riderId << "," << r.driverId << ","
                 << r.distance << "," << r.fare << "," << r.status << "," << r.timestamp << endl;
        }
        file.close();
    }

    // Load rides from file and return highest ride number found
    int loadRidesFromFile(const string& filename, const string& cancelledFilename) {
        int maxRideNum = 1000; // Default starting number

        // Load active rides
        ifstream file(filename);
        bool first = true;
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (line.empty()) continue;
                if (first) { first = false; continue; } // Skip header
                stringstream ss(line);
                string fields[7];
                for (int i = 0; i < 7; i++) {
                    if (!getline(ss, fields[i], ',')) break;
                }
                if (fields[0].empty()) continue;
                // Get number from "RIDE1234"
                if (fields[0].substr(0, 4) == "RIDE") {
                    try {
                        int num = stoi(fields[0].substr(4));
                        if (num > maxRideNum) maxRideNum = num;
                    } catch (...) {}
                }
                double dist = 0.0, fare = 0.0;
                try {
                    if (!fields[3].empty()) dist = stod(fields[3]);
                    if (!fields[4].empty()) fare = stod(fields[4]);
                } catch (...) {}
                Ride r(fields[0], fields[1], fields[2], dist, fare, fields[6]);
                r.status = fields[5];
                addRide(r); // Add without duplicates
            }
            file.close();
        }

        // Load cancelled rides
        ifstream cancelledFile(cancelledFilename);
        first = true;
        if (cancelledFile.is_open()) {
            string line;
            while (getline(cancelledFile, line)) {
                if (line.empty()) continue;
                if (first) { first = false; continue; } // Skip header
                stringstream ss(line);
                string fields[7];
                for (int i = 0; i < 7; i++) {
                    if (!getline(ss, fields[i], ',')) break;
                }
                if (fields[0].empty()) continue;
                if (fields[0].substr(0, 4) == "RIDE") {
                    try {
                        int num = stoi(fields[0].substr(4));
                        if (num > maxRideNum) maxRideNum = num;
                    } catch (...) {}
                }
                double dist = 0.0, fare = 0.0;
                try {
                    if (!fields[3].empty()) dist = stod(fields[3]);
                    if (!fields[4].empty()) fare = stod(fields[4]);
                } catch (...) {}
                Ride r(fields[0], fields[1], fields[2], dist, fare, fields[6]);
                r.status = fields[5];
                addCancelledRide(r); // Add without duplicates
            }
            cancelledFile.close();
        }
        return maxRideNum;
    }

    // Count completed rides
    int getCompletedCount() const {
        return count_if(activeRides.begin(), activeRides.end(),
                        [](const auto& p) { return p.second.status == "Completed"; });
    }

    // Count cancelled rides
    int getCancelledCount() const {
        return cancelledRides.size();
    }

    // Count pending rides
    int getPendingCount() const {
        return count_if(activeRides.begin(), activeRides.end(),
                        [](const auto& p) { return p.second.status == "Pending"; });
    }

    // Get active rides map
    const unordered_map<string, Ride>& getActiveRidesMap() const { return activeRides; }

    // Get cancelled rides map
    const unordered_map<string, Ride>& getCancelledRidesMap() const { return cancelledRides; }

    // Get all rides (for saving)
    vector<Ride> getAllRides() const {
        vector<Ride> all;
        for (const auto& p : activeRides) all.push_back(p.second);
        for (const auto& p : cancelledRides) all.push_back(p.second);
        return all;
    }
};

// Bubble sort for drivers by name
void bubbleSortByName(vector<Driver>& drivers) {
    int n = drivers.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (drivers[j].name > drivers[j + 1].name) {
                swap(drivers[j], drivers[j + 1]);
            }
        }
    }
}

// Quick sort for drivers by rating
int partitionByRating(vector<Driver>& drivers, int low, int high) {
    double pivot = drivers[high].rating;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (drivers[j].rating >= pivot) {
            i++;
            swap(drivers[i], drivers[j]);
        }
    }
    swap(drivers[i + 1], drivers[high]);
    return i + 1;
}

void quickSortByRating(vector<Driver>& drivers, int low, int high) {
    if (low < high) {
        int pi = partitionByRating(drivers, low, high);
        quickSortByRating(drivers, low, pi - 1);
        quickSortByRating(drivers, pi + 1, high);
    }
}

// Linear search for driver by name
int linearSearchByName(const vector<Driver>& drivers, const string& name) {
    for (size_t i = 0; i < drivers.size(); i++) {
        if (drivers[i].name == name)
            return static_cast<int>(i);
    }
    return -1; // Not found
}

// Binary search for driver by name
int binarySearchByName(const vector<Driver>& drivers, const string& name) {
    int left = 0, right = static_cast<int>(drivers.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (drivers[mid].name == name)
            return mid;
        if (drivers[mid].name < name)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1; // Not found
}

// Class for reports and algorithm demos
class ReportManager {
public:
    // Save full analytics report to text file
    static void generateAnalyticsReport(
        const DriverManager& dm,
        const RiderManager& rm,
        const RideManager& rmgr,
        const string& filename) {
        ofstream report(filename);
        if (!report.is_open()) {
            cout << "Warning: Could not create report file." << endl;
            return;
        }
        report << "=== Mini-Uber Analytics Report ===" << endl << endl;
        report << "Total Completed Rides: " << rmgr.getCompletedCount() << endl;
        report << "Total Cancelled Rides: " << rmgr.getCancelledCount() << endl;
        report << "Total Pending Rides: " << rmgr.getPendingCount() << endl;
        string topDriverId = "";
        int maxRides = -1;
        for (int i = 0; i < dm.getDriverList().size(); i++) {
            if (dm.getDriverList()[i].totalRides > maxRides) {
                maxRides = dm.getDriverList()[i].totalRides;
                topDriverId = dm.getDriverList()[i].id;
            }
        }
        // If no driver has completed rides
        if (maxRides <= 0 || topDriverId.empty()) {
            report << "Most Active Driver: N/A" << endl;
        } else {
            report << "Most Active Driver: " << dm.getDriver(topDriverId).name
                   << " (ID: " << topDriverId << ", Rides: " << maxRides << ")" << endl;
        }
        report << endl << "Earnings per Driver:" << endl;
        for (const auto& d : dm.getDriverList()) {
            double earnings = rmgr.getEarningsByDriver(d.id);
            report << d.name << " (" << d.id << "): $" << fixed << setprecision(2) << earnings << endl;
        }
        string topRiderId = "";
        int maxBookings = -1;
        for (const auto& p : rm.getMap()) {
            if (p.second.totalBookings > maxBookings) {
                maxBookings = p.second.totalBookings;
                topRiderId = p.first;
            }
        }
        // If no rider has bookings
        if (maxBookings <= 0 || topRiderId.empty()) {
            report << endl << "Top Rider: N/A" << endl;
        } else {
            report << endl << "Top Rider: " << rm.getRider(topRiderId).name
                   << " (Bookings: " << maxBookings << ")" << endl;
        }
        report.close();
    }

    // Show ride summary on screen
    static void displaySummary(
        const DriverManager& dm,
        const RiderManager& rm,
        const RideManager& rmgr) {
        cout << endl << "--- Ride Reports ---" << endl;
        cout << "Total Completed Rides: " << rmgr.getCompletedCount() << endl;
        cout << "Total Cancelled Rides: " << rmgr.getCancelledCount() << endl;
        cout << "Total Pending Rides: " << rmgr.getPendingCount() << endl;
        double totalEarnings = 0.0, totalDistance = 0.0;
        for (const auto& p : rmgr.getActiveRidesMap()) {
            const Ride& r = p.second;
            if (r.status == "Completed") {
                totalEarnings += r.fare;
                totalDistance += r.distance;
            }
        }
        int completed = rmgr.getCompletedCount();
        double avgDistance = completed ? totalDistance / completed : 0.0;
        double totalRating = 0.0;
        int driverCount = dm.getDriverList().size();
        for (const auto& d : dm.getDriverList()) totalRating += d.rating;
        double avgRating = driverCount ? totalRating / driverCount : 0.0;
        cout << "Total Earnings: $" << fixed << setprecision(2) << totalEarnings << endl;
        cout << "Average Ride Distance: " << fixed << setprecision(2) << avgDistance << " km" << endl;
        cout << "Average Driver Rating: " << fixed << setprecision(2) << avgRating << endl;
    }

    // Compare sorting and searching algorithms
    static void demonstrateAlgorithms(const vector<Driver>& drivers) {
        if (drivers.empty()) {
            cout << "No drivers to demonstrate algorithms." << endl;
            return;
        }
        cout << endl << "=== Algorithm Comparison Demo ===" << endl;
        vector<Driver> driversCopy;

        // Use exactly 100 drivers for demo
        int demoSize = min(100, (int)drivers.size());
        vector<Driver> demoDrivers(drivers.begin(), drivers.begin() + demoSize);

        // Add dummy drivers if needed to reach 100
        while (demoDrivers.size() < 100) {
            string id = "D" + to_string(demoDrivers.size() + 1);
            string name = "Driver" + to_string(demoDrivers.size() + 1);
            string contact = "0000000000";
            double rating = 4.0 + (demoDrivers.size() % 10) * 0.1;
            demoDrivers.push_back(Driver(id, name, contact, rating));
        }

        // Time bubble sort
        driversCopy = demoDrivers;
        auto start = high_resolution_clock::now();
        bubbleSortByName(driversCopy);
        auto stop = high_resolution_clock::now();
        auto bubbleTime = duration_cast<microseconds>(stop - start);
        cout << "Bubble Sort Time (by name): " << bubbleTime.count() << " microseconds" << endl;

        // Time quick sort
        driversCopy = demoDrivers;
        start = high_resolution_clock::now();
        if (!driversCopy.empty()) quickSortByRating(driversCopy, 0, driversCopy.size() - 1);
        stop = high_resolution_clock::now();
        auto quickTime = duration_cast<microseconds>(stop - start);
        cout << "Quick Sort Time (by rating): " << quickTime.count() << " microseconds" << endl;

        // Pick random driver for search demo
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(0, static_cast<int>(demoDrivers.size()) - 1);
        int randomIndex = dis(gen);
        string target = demoDrivers[randomIndex].name;

        // Time linear search
        start = high_resolution_clock::now();
        int linIdx = linearSearchByName(demoDrivers, target);
        stop = high_resolution_clock::now();
        auto linTime = duration_cast<nanoseconds>(stop - start);

        // Time binary search on sorted list
        vector<Driver> sortedByName = demoDrivers;
        bubbleSortByName(sortedByName);
        start = high_resolution_clock::now();
        int binIdx = binarySearchByName(sortedByName, target);
        stop = high_resolution_clock::now();
        auto binTime = duration_cast<nanoseconds>(stop - start);

        cout << "Linear Search Time: " << linTime.count() << " nanoseconds" << endl;
        cout << "Binary Search Time: " << binTime.count() << " nanoseconds" << endl;
        cout << "Search target: " << target << endl;

        if (linIdx != -1) {
            cout << "Linear found: " << demoDrivers[linIdx].name << " (ID: " << demoDrivers[linIdx].id << ") at index " << linIdx << endl;
        } else {
            cout << "Linear: Not found" << endl;
        }

        if (binIdx != -1) {
            cout << "Binary found: " << sortedByName[binIdx].name << " (ID: " << sortedByName[binIdx].id << ") at index " << binIdx << endl;
        } else {
            cout << "Binary: Not found" << endl;
        }
    }
};

// Class for admin login - Accepts username: "Ali", "admin", or "aalyan"; password: "123"
class AdminAuthentication {
public:
    // Accepts username: "Ali", "admin", or "aalyan"; password: "123"
    static bool login() {
        string username, password;
        cout << "Enter Admin Username: ";
        getline(cin, username);
        cout << "Enter Admin Password: ";
        getline(cin, password);
        if ((username == "Ali" || username == "admin" || username == "aalyan") &&
            (password == "123")) {
            cout << "Admin login successful!" << endl;
            return true;
        }
        cout << "Invalid admin credentials!" << endl;
        return false;
    }
};

// Main system controller
class RideSharingSystem {
private:
    DriverManager driverMgr;
    RiderManager riderMgr;
    RideManager rideMgr;
    static int timestampCounter;
    int rideCounter; // Loaded from file

    // Generate unique timestamp
    string getCurrentTimestamp() {
        return "TS" + to_string(++timestampCounter);
    }

    // Get valid number from user input
    double getValidDouble(const string& prompt, double minVal, double maxVal) {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val && val >= minVal && val <= maxVal) {
                cin.ignore();
                return val;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input Enter a number which is between " << minVal << " and " << maxVal << "." << endl;
        }
    }

    // Mark ride as completed
    void completeRide(const string& rideId) {
        if (!rideMgr.hasRide(rideId)) {
            cout << "Ride not found!" << endl;
            return;
        }
        Ride r = rideMgr.getRide(rideId);
        if (r.status != "Assigned") {
            cout << "Assigned rides can be completed only " << endl;
            return;
        }
        r.status = "Completed";
        r.fare = r.distance * 2.5;
        Driver d = driverMgr.getDriver(r.driverId);
        d.totalEarnings += r.fare;
        // d.totalRides++;  // REMOVED: updateRating() already increments this
        Rider rider = riderMgr.getRider(r.riderId);
        // rider.totalBookings++;  // REMOVED: already incremented at booking time
        riderMgr.setRider(r.riderId, rider);
        d.available = true;
        driverMgr.setDriver(r.driverId, d);
        rideMgr.setRide(rideId, r);
        cout << "Ride " << rideId << " completed successfully!" << endl;
        cout << "Fare: RS" << fixed << setprecision(2) << r.fare << endl;
    }

public:
    // Constructor: load data from files or create default data
    RideSharingSystem() {
        driverMgr.loadFromFile("drivers_data.csv");
        riderMgr.loadFromFile("riders_data.csv");

        // Load both ride files to find max ride number
        int maxRideNum = rideMgr.loadRidesFromFile("rides_data.csv", "cancelled_data_rides.csv");
        rideCounter = maxRideNum;

        // Create default drivers if file is empty
        if (driverMgr.getDriverList().empty()) {
            driverMgr.addDriver(Driver("1", "Muhammad Ali", "1122", 1));
            driverMgr.addDriver(Driver("2", "Khan ", "15", 2));
            driverMgr.addDriver(Driver("3", "Haider", "1155", 3));
            driverMgr.addDriver(Driver("4", "Aan", "1311", 4));
            driverMgr.addDriver(Driver("5", "Aalyan", "031", 5));
            driverMgr.saveToFile("drivers_data.csv");
        }

        // Create default riders if file is empty
        if (riderMgr.getMap().empty()) {
            riderMgr.addRider(Rider("1", "Shafeeq", "34567"));
            riderMgr.addRider(Rider("2", "abdullah", "4321"));
            riderMgr.addRider(Rider("3", "safwan", "6543"));
            riderMgr.addRider(Rider("4", "abubakar", "6677"));
            riderMgr.saveToFile("riders_data.csv");
        }
    }

    // Destructor: save all data before exit
    ~RideSharingSystem() {
        driverMgr.saveToFile("drivers_data.csv");
        riderMgr.saveToFile("riders_data.csv");
        rideMgr.saveRidesToFile("rides_data.csv");
        rideMgr.saveCancelledRidesToFile("cancelled_data_rides.csv");
    }

    // Show main menu
    void displayMainMenu() {
        cout << endl << "       Ride Sharing System         " << endl;
         cout << "1. Admin Panel" << endl;
        cout << "2. Rider Menu" << endl;
        cout << "3. Driver Menu" << endl;
        cout << "4. Exit" << endl;
        cout << "Choose an option: ";
    }

    // Admin menu
    void adminMenu() {
        if (!AdminAuthentication::login()) {
            cout << "Access denied to Admin Panel." << endl;
            return;
        }
        int choice;
        do {
            cout << endl << "Admin's Menu:" << endl;
            cout << "1. View All Riders" << endl;
            cout << "2. View All Drivers" << endl;
            cout << "3. View Ride Reports" << endl;
            cout << "4. Export Analytics Report" << endl;
            cout << "5. Algorithm Comparison Demo" << endl;
            cout << "6. Search Driver by ID or Name" << endl;
            cout << "7. Sort Drivers by Rating" << endl; 
            cout << "8. Sort Drivers by Name" << endl;
            cout << "9. Add New Driver" << endl;
            cout << "10. Add New Rider" << endl;
            cout << "0. Back to Main" << endl;
            cout << "Choice: ";
            cin >> choice;
            cin.ignore();
            switch (choice) {
                
                case 1: {
                    cout << endl << "--- All Riders ---" << endl;
                    for (const auto& r : riderMgr.getAllRiders()) {
                        cout << "ID: " << r.id << " | Name: " << r.name
                             << " | Bookings: " << r.totalBookings << endl;
                    }
                    break;
                }case 2: {
                    cout << endl << "--- All Drivers ---" << endl;
                    for (const auto& d : driverMgr.getDriverList()) {
                        cout << "ID: " << d.id << " | Name: " << d.name
                             << " | Status: " << (d.available ? "Free" : "Busy")
                             << " | Rating: " << fixed << setprecision(2) << d.rating << endl;
                    }
                    break;
                }
                case 3:
                    ReportManager::displaySummary(driverMgr, riderMgr, rideMgr);
                    break;
                case 4:
                    ReportManager::generateAnalyticsReport(driverMgr, riderMgr, rideMgr, "analytics_report.txt");
                    cout << "Report exported to analytics_report.txt" << endl;
                    break;
                case 5:
                    ReportManager::demonstrateAlgorithms(driverMgr.getDriverList());
                    break;
               case 6: {
                    string input;
                    cout << "Enter Driver ID or Name to search: ";
                    getline(cin, input);
                    if (driverMgr.hasDriver(input)) {
                        Driver d = driverMgr.getDriver(input);
                        cout << "Found by ID: " << d.name << " (Rating: " << fixed << setprecision(2) << d.rating << ")" << endl;
                    } else {
                        bool found = false;
                        for (const auto& d : driverMgr.getDriverList()) {
                            if (d.name == input) {
                                cout << "Found by Name: ID=" << d.id << ", Rating=" << fixed << setprecision(2) << d.rating << endl;
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Driver not found." << endl;
                        }
                    }
                    break;
                }
                case 7: {
                    driverMgr.sortByRating();
                    driverMgr.saveToFile("drivers_data.csv");
                    cout << "Drivers sorted by rating and saved to file!" << endl;
                    break;
                } case 8: {
                    driverMgr.sortByName();
                    driverMgr.saveToFile("drivers_data.csv");
                    cout << "Drivers sorted by name and saved to file!" << endl;
                    break;
                }
                
                case 9: {
                    cout << endl << "--- Add New Driver ---" << endl;
                    string id, name, contact;
                    cout << "Driver ID: "; getline(cin, id);
                    if (id.empty() || driverMgr.hasDriver(id)) {
                        cout << "Invalid or duplicate ID!" << endl;
                        break;
                    }
                    cout << "Name: "; getline(cin, name);
                    cout << "Contact: "; getline(cin, contact);
                    double rating = getValidDouble("Rating (0.0-5.0): ", 0.0, 5.0);
                    Driver newDriver(id, name, contact, rating);
                    driverMgr.addDriver(newDriver);
                    driverMgr.saveToFile("drivers_data.csv");
                    cout << "Driver added successfully!" << endl;
                    break;
                }
                case 10: {
                    cout << endl << "--- Add New Rider ---" << endl;
                    string id, name, contact;
                    cout << "Rider ID: "; getline(cin, id);
                    if (id.empty() || riderMgr.hasRider(id)) {
                        cout << "Invalid or duplicate ID!" << endl;
                        break;
                    }
                    cout << "Name: "; getline(cin, name);
                    cout << "Contact: "; getline(cin, contact);
                    riderMgr.addRider(Rider(id, name, contact));
                    riderMgr.saveToFile("riders_data.csv");
                    cout << "Rider added successfully!" << endl;
                    break;
                }
                case 0: return;
                default: cout << "Invalid choice!" << endl;
            }
        } while (true);
    }

    // Rider menu
    void riderMenu() {
        string riderId;
        cout << "Enter your Rider ID: ";
        getline(cin, riderId);
        if (riderId.empty() || !riderMgr.hasRider(riderId)) {
            cout << "Invalid or unknown rider ID!" << endl;
            return;
        }
        int choice;
        do {
            Rider rider = riderMgr.getRider(riderId);
            cout << endl << "[RIDER] Welcome, " << rider.name << "!" << endl;
            cout << "1. Book a Ride" << endl;
            cout << "2. View My Bookings" << endl;
            cout << "3. Cancel a Ride" << endl;
            cout << "4. Back" << endl;
            cout << "Choice: ";
            cin >> choice;
            cin.ignore();
            switch (choice) {
                case 1: {
                    cout << endl << "--- Book a Ride ---" << endl;
                    double distance = getValidDouble("Enter trip distance (km): ", 0.1, 1000.0);
                    vector<Driver> availableDrivers;
                    for (const auto& d : driverMgr.getDriverList()) {
                        if (d.available) {
                            availableDrivers.push_back(d);
                        }
                    }
                    if (availableDrivers.empty()) {
                        cout << "No available drivers at the moment." << endl;
                        break;
                    }
                    cout << "Available Drivers:" << endl;
                    for (const auto& d : availableDrivers) {
                        cout << "ID: " << d.id << " | Name: " << d.name
                             << " | Rating: " << fixed << setprecision(2) << d.rating << endl;
                    }
                    string chosenDriverId;
                    cout << "Enter Driver ID to select: ";
                    getline(cin, chosenDriverId);
                    bool found = false;
                    for (const auto& d : availableDrivers) {
                        if (d.id == chosenDriverId) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Invalid or unavailable driver ID!" << endl;
                        break;
                    }
                    string rideId = "RIDE" + to_string(++rideCounter);
                    Ride newRide(rideId, riderId, chosenDriverId, distance, 0.0, getCurrentTimestamp());
                    newRide.status = "Assigned";
                    rideMgr.addRide(newRide); // Add without duplicates
                    Driver d = driverMgr.getDriver(chosenDriverId);
                    d.available = false;
                    driverMgr.setDriver(chosenDriverId, d);
                    // Increase rider's booking count
                    Rider r = riderMgr.getRider(riderId);
                    r.totalBookings++;
                    riderMgr.setRider(riderId, r);
                    cout << "Ride booked with " << d.name << "! (ID: " << rideId << ")" << endl;
                    break;
                }
                case 2: {
                    auto rides = rideMgr.getRidesByRider(riderId);
                    cout << endl << "--- Your Bookings ---" << endl;
                    if (rides.empty()) {
                        cout << "No rides found." << endl;
                    } else {
                        for (size_t i = 0; i < rides.size(); i++) {
                            const Ride& r = rides[i];
                            cout << (i+1) << ". Ride: " << r.rideId << " | Status: " << r.status;
                            if (r.status == "Completed") {
                                cout << " | Driver: " << r.driverId
                                     << " | Distance: " << fixed << setprecision(2) << r.distance << " km"
                                     << " | Fare: $" << fixed << setprecision(2) << r.fare;
                                cout << " | [Rate]";
                            }
                            cout << endl;
                        }
                        cout << "Enter ride number to rate (or 0 to skip): ";
                        int idx;
                        cin >> idx;
                        cin.ignore();
                        if (idx > 0 && idx <= (int)rides.size()) {
                            Ride& r = rides[idx-1];
                            if (r.status == "Completed") {
                                double rating;
                                cout << "Rate driver " << r.driverId << " (1.0-5.0): ";
                                cin >> rating;
                                cin.ignore();
                                if (rating >= 1.0 && rating <= 5.0) {
                                    Driver d = driverMgr.getDriver(r.driverId);
                                    d.updateRating(rating);
                                    driverMgr.setDriver(r.driverId, d);
                                    cout << "Thank you for your feedback!" << endl;
                                } else {
                                    cout << "Invalid rating." << endl;
                                }
                            } else {
                                cout << "Only completed rides can be rated." << endl;
                            }
                        }
                    }
                    break;
                }
                case 3: {
                    string rideId;
                    cout << "Enter Ride ID to cancel: ";
                    getline(cin, rideId);
                    if (rideId.empty() || !rideMgr.hasRide(rideId)) {
                        cout << "Invalid ride ID!" << endl;
                        break;
                    }
                    Ride r = rideMgr.getRide(rideId);
                    if (r.riderId != riderId) {
                        cout << "You don't own this ride!" << endl;
                        break;
                    }
                    if (r.status != "Pending" && r.status != "Assigned") {
                        cout << "Only Pending/Assigned rides can be cancelled." << endl;
                        break;
                    }
                    if (rideMgr.cancelRide(rideId)) {
                        if (!r.driverId.empty()) {
                            Driver d = driverMgr.getDriver(r.driverId);
                            d.available = true;
                            driverMgr.setDriver(r.driverId, d);
                        }
                        cout << "Ride " << rideId << " cancelled successfully." << endl;
                    } else {
                        cout << "Failed to cancel ride." << endl;
                    }
                    break;
                }
                case 4: return;
                default: cout << "Invalid choice!" << endl;
            }
        } while (true);
    }

    // Driver menu
    void driverMenu() {
        string driverId;
        cout << "Enter your Driver ID: ";
        getline(cin, driverId);
        if (driverId.empty() || !driverMgr.hasDriver(driverId)) {
            cout << "Invalid or unknown driver ID!" << endl;
            return;
        }
        int choice;
        do {
            Driver d = driverMgr.getDriver(driverId);
            cout << endl << "[DRIVER] Welcome, " << d.name << "!" << endl;
            cout << "Status: " << (d.available ? "Available" : "Busy") << endl;
            cout << "Total Rides: " << d.totalRides << endl;
            cout << "Rating: " << fixed << setprecision(2) << d.rating << endl;
            cout << "Total Earnings: $" << fixed << setprecision(2) << d.totalEarnings << endl;
            cout << endl << "1. View Completed Rides" << endl;
            cout << "2. Toggle Availability" << endl;
            cout << "3. Complete a Ride" << endl;
            cout << "4. Back" << endl;
            cout << "Choice: ";
            cin >> choice;
            cin.ignore();
            switch (choice) {
                case 1: {
                    auto rides = rideMgr.getRidesByStatus("Completed");
                    cout << endl << "--- Completed Rides ---" << endl;
                    bool found = false;
                    for (const auto& r : rides) {
                        if (r.driverId == driverId) {
                            cout << "Ride: " << r.rideId << " | Rider: " << r.riderId
                                 << " | Distance: " << r.distance << " km"
                                 << " | Fare: $" << fixed << setprecision(2) << r.fare << endl;
                            found = true;
                        }
                    }
                    if (!found) cout << "No completed rides yet." << endl;
                    break;
                }
                case 2: {
                    d.available = !d.available;
                    driverMgr.setDriver(driverId, d);
                    cout << "Availability set to " << (d.available ? "Available" : "Busy") << endl;
                    break;
                }
                case 3: {
                    string rideId;
                    cout << "Enter Ride ID to complete: ";
                    getline(cin, rideId);
                    if (rideId.empty() || !rideMgr.hasRide(rideId)) {
                        cout << "Invalid ride ID!" << endl;
                        break;
                    }
                    Ride r = rideMgr.getRide(rideId);
                    if (r.driverId != driverId) {
                        cout << "This ride is not assigned to you!" << endl;
                        break;
                    }
                    if (r.status != "Assigned") {
                        cout << "Only Assigned rides can be completed." << endl;
                        break;
                    }
                    completeRide(rideId);
                    break;
                }
                case 4: return;
                default: cout << "Invalid choice!" << endl;
            }
        } while (true);
    }
};

// Static member initialization
int RideSharingSystem::timestampCounter = 0;

// Main function: program starts here
int main() {
    RideSharingSystem system;
    int choice;
    cout << "Ride-Sharing Management System Mini Uber" << endl;
    do {
        system.displayMainMenu();
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1: system.adminMenu(); break;
            case 2: system.riderMenu(); break;
            case 3: system.driverMenu(); break;
            case 4:
                cout << "Saving and exiting..." << endl;
                return 0;
            default:
                cout << "Invalid option!" << endl;
        }
    } while (true);
}
