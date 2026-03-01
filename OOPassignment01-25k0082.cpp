#include <iostream>
#include <string>
#include <sstream>

std::string intToStr(int n) { std::stringstream ss; ss << n; return ss.str(); }
std::string intToStr(long long n) { std::stringstream ss; ss << n; return ss.str(); }

using namespace std;

class Engine {
private:
    string transmissionType;   
    int engineCC;           
    int horsepower;
    int torque;             
    string fuelType;           

    // Q. const: this is a physical constant that must never change at runtime
    const int MIN_CC;

public:
    //Q. Used when creating an Engine placeholder before real data is known
    Engine() : transmissionType("Manual"), engineCC(1000),
               horsepower(70), torque(100), fuelType("Petrol"), MIN_CC(600) {}

    // Q.Used when full engine specs are available at creation time
    Engine(string trans, int cc, int hp, int tq, string fuel)
        : transmissionType(trans), engineCC(cc),
          horsepower(hp), torque(tq), fuelType(fuel), MIN_CC(600) {}

    //Q. Used when Vehicle copies its engine during assignment/passing by value
    Engine(const Engine& e)
        : transmissionType(e.transmissionType), engineCC(e.engineCC),
          horsepower(e.horsepower), torque(e.torque),
          fuelType(e.fuelType), MIN_CC(e.MIN_CC) {}


    // Q. const members can't be re-assigned, so we copy all mutable members
    Engine& operator=(const Engine& e) {
        if (this != &e) {
            transmissionType = e.transmissionType;
            engineCC = e.engineCC;
            horsepower = e.horsepower;
            torque = e.torque;
            fuelType = e.fuelType;
        }
        return *this;
    }
    string getTransmission() const { return transmissionType; }
    int getCC() const { return engineCC; }
    string getFuelType() const { return fuelType; }
    int getHP() const { return horsepower; }
    int getTorque() const { return torque; }

    void setTransmission(string t) { transmissionType = t; }
    void setCC(int cc)    { if (cc >= MIN_CC) engineCC = cc; }
    void setFuelType(string f)  { fuelType = f; }
    void setHP(int hp) { if (hp > 0) horsepower = hp; }

    
    void displayEngineInfo() const {
        cout << "    Engine    : " << engineCC << " cc | "
             << transmissionType << " | " << fuelType << "\n"
             << "    Power     : " << horsepower << " hp | "
             << torque << " Nm\n";
    }

    
    bool isHighPerformance() const { return horsepower > 200; }


    double calculateFuelEfficiency() const {
        double base = 25.0 - (engineCC / 200.0);
        if (fuelType == "Diesel")   base += 3.0;
        if (fuelType == "Hybrid")   base += 5.0;
        if (fuelType == "Electric") base  = 0.0;
        return (base < 5.0) ? 5.0 : base;
    }

    
    bool validateEngineData() const {
        return (engineCC >= MIN_CC && horsepower > 0 && torque > 0
                && !transmissionType.empty() && !fuelType.empty());
    }
};


class Vehicle {
private:
    string make;        
    string model;       
    int year;        
    int mileage;     
    string color;
    string bodyType;    

    Engine engine;      

    // Q. const: business rule that must not change per-object
    const int MIN_YEAR;

public:
    // Q. Needed to create a Vehicle array element or placeholder
    Vehicle() : make("Unknown"), model("Unknown"), year(2020),
                mileage(0), color("Blue"), bodyType("Sedan"), MIN_YEAR(1990) {}

    // WHY: Used when full vehicle details are known at listing time
    Vehicle(string mk, string mdl, int yr, int mil,
            string col, string body, Engine eng)
        : make(mk), model(mdl), year(yr), mileage(mil),
          color(col), bodyType(body), engine(eng), MIN_YEAR(1990) {}

    // WHY: Used when CarListing copies a Vehicle during assignment
    Vehicle(const Vehicle& v)
        : make(v.make), model(v.model), year(v.year),
          mileage(v.mileage), color(v.color), bodyType(v.bodyType),
          engine(v.engine), MIN_YEAR(v.MIN_YEAR) {}


    Vehicle& operator=(const Vehicle& v) {
        if (this != &v) {
            make = v.make;
            model = v.model;
            year = v.year;
            mileage = v.mileage;
            color  = v.color;
            bodyType = v.bodyType;
            engine = v.engine;
        }
        return *this;
    }
    string getMake()  const { return make; }
    string getModel()  const { return model; }
    int    getYear()  const { return year; }
    int    getMileage() const { return mileage; }
    string getColor()   
	const { return color; }
    string getBodyType()const { return bodyType; }
    Engine getEngine()  const { return engine; }

    void setMileage(int m)   { if (m >= 0) mileage = m; }
    void setColor(string c)  { color = c; }
    void setEngine(Engine e) { engine = e; }

    double calculateDepreciation() const {
        int age = 2026 - year;
        double lost = age * 0.10;
        return (lost > 0.90) ? 0.90 : lost;
    }

    void displayFullSpecs() const {
        cout << "    Make      : " << make     << "\n"
             << "    Model     : " << model    << "\n"
             << "    Year      : " << year     << "\n"
             << "    Mileage   : " << mileage  << " km\n"
             << "    Color     : " << color    << "\n"
             << "    Body Type : " << bodyType << "\n";
        engine.displayEngineInfo();
        cout << "    Depreciation  : " << (int)(calculateDepreciation() * 100) << "% of value lost\n";
    }

    
    bool compareWith(const Vehicle& other) const {
        return (year > other.year && mileage < other.mileage);
    }

    bool validateDetails() const {
        return (!make.empty() && !model.empty() &&
                year >= MIN_YEAR && year <= 2026 &&
                mileage >= 0 && engine.validateEngineData());
    }
};


class InspectionReport {
private:
    int    reportID;
    string inspectorName;
    string inspectionDate;
    int    engineScore;     // out of 100
    int    bodyScore;
    int    interiorScore;

    // Q. static: tracks total inspections done across ALL InspectionReport
    static int totalInspections;

    // Q.const: pass/fail threshold is a business rule, same for every report
    const int PASS_THRESHOLD;

public:
    // Q. Used to create an empty report slot in an array
    InspectionReport()
        : reportID(0), inspectorName("N/A"), inspectionDate("N/A"),
          engineScore(0), bodyScore(0), interiorScore(0), PASS_THRESHOLD(60) {
        totalInspections++;
    }

    //Q. Used when booking a real inspection with all details known
    InspectionReport(int id, string inspector, string date,
                     int eng, int bod, int intr)
        : reportID(id), inspectorName(inspector), inspectionDate(date),
          engineScore(eng), bodyScore(bod), interiorScore(intr),
          PASS_THRESHOLD(60) {
        totalInspections++;
    }

    // Q. Used when duplicating a report for archiving purposes
    InspectionReport(const InspectionReport& r)
        : reportID(r.reportID), inspectorName(r.inspectorName),
          inspectionDate(r.inspectionDate), engineScore(r.engineScore),
          bodyScore(r.bodyScore), interiorScore(r.interiorScore),
          PASS_THRESHOLD(r.PASS_THRESHOLD) {}


    InspectionReport& operator=(const InspectionReport& r) {
        if (this != &r) {
            reportID       = r.reportID;
            inspectorName  = r.inspectorName;
            inspectionDate = r.inspectionDate;
            engineScore    = r.engineScore;
            bodyScore      = r.bodyScore;
            interiorScore  = r.interiorScore;
        }
        return *this;
    }
    int    getReportID()       const { return reportID; }
    string getInspectorName()  const { return inspectorName; }
    bool   getPassed()         const { return isPassed(); }

    // Q. static: total inspection count is a class-level fact, not per-object
    static int getTotalInspections() { return totalInspections; }


    void generateReport() {
        cout << "\n  [Inspection Report]\n"
             << "    Report ID  : " << reportID       << "\n"
             << "    Inspector  : " << inspectorName  << "\n"
             << "    Date       : " << inspectionDate << "\n";
        displayReport();
    }


    void displayReport() const {
        int avg = (engineScore + bodyScore + interiorScore) / 3;
        cout << "    Engine Score   : " << engineScore   << " out of 100\n"
             << "    Body Score     : " << bodyScore     << " out of 100\n"
             << "    Interior Score : " << interiorScore << " out of 100\n"
             << "    Average Score  : " << avg           << " out of 100\n"
             << "    Result         : "
             << (isPassed() ? "PASSED" : "FAILED") << "\n";
    }

    
    bool isPassed() const {
        return ((engineScore + bodyScore + interiorScore) / 3) >= PASS_THRESHOLD;
    }

    void updateCheckpoint(string section, int score) {
        if (score < 0 || score > 100) {
            cout << "    Invalid score (must be 0-100).\n"; return;
        }
        if      (section == "engine")   engineScore   = score;
        else if (section == "body")     bodyScore     = score;
        else if (section == "interior") interiorScore = score;
        else { cout << "    Unknown section: " << section << "\n"; return; }
        cout << "    Checkpoint '" << section
             << "' updated to " << score << " out of 100.\n";
    }
};
int InspectionReport::totalInspections = 0;

class CarListing {
private:
    int     listingID;
    double  price;           
    string  status;          
    string  postDate;
    int     viewCount;
    bool    isFeatured;

    Vehicle vehicle;         // COMPOSITION : owns the vehicle

    //Q.static: these track platform-wide state shared by ALL listings
    static int totalActiveListings;
    static int nextID;

    //Q. const: minimum price is a platform policy that shouldn't vary per object
    const double MIN_PRICE;

public:
    // Q.: Used to initialise array elements before filling with real data
    CarListing()
        : listingID(++nextID), price(10000.0), status("Pending"),
          postDate("2026-01-01"), viewCount(0), isFeatured(false),
          MIN_PRICE(10000.0) {}

    //Q.: Used when a seller creates a real listing with all details
    CarListing(double pr, string date, Vehicle v)
        : listingID(++nextID),
          price(pr >= 10000.0 ? pr : 10000.0),
          status("Pending"), postDate(date),
          viewCount(0), isFeatured(false), vehicle(v), MIN_PRICE(10000.0) {}

    // Q.: Used when duplicating a listing (e.g. re-listing a sold car)
    CarListing(const CarListing& cl)
        : listingID(cl.listingID), price(cl.price), status(cl.status),
          postDate(cl.postDate), viewCount(cl.viewCount),
          isFeatured(cl.isFeatured), vehicle(cl.vehicle),
          MIN_PRICE(cl.MIN_PRICE) {}


    CarListing& operator=(const CarListing& cl) {
        if (this != &cl) {
            listingID  = cl.listingID;
            price      = cl.price;
            status     = cl.status;
            postDate   = cl.postDate;
            viewCount  = cl.viewCount;
            isFeatured = cl.isFeatured;
            vehicle    = cl.vehicle;
        }
        return *this;
    }
    int     getListingID()  const { return listingID; }
    double  getPrice()      const { return price; }
    string  getStatus()     const { return status; }
    string  getPostDate()   const { return postDate; }
    int     getViewCount()  const { return viewCount; }
    Vehicle getVehicle()    const { return vehicle; }

    void setPrice(double p)    { if (p >= MIN_PRICE) price = p; }
    void setStatus(string s)   { status = s; }
    void setVehicle(Vehicle v) { vehicle = v; }

    // Q. static: active listing count is platform-level data, not per-listing
    static int getTotalActiveListings() { return totalActiveListings; }


    void submitForApproval() {
        status = "Pending";
        cout << "  Listing #" << listingID << " submitted for admin approval.\n";
    }

    void markAsSold() {
        if (status == "Active") totalActiveListings--;
        status = "Sold";
        cout << "  Listing #" << listingID << " marked as SOLD.\n";
    }

    void featureListing() {
        isFeatured = true;
        cout << "  Listing #" << listingID << " is now FEATURED.\n";
    }

    
    void displayListing() const {
        cout << "\n  --- Listing #" << listingID
             << "  Status    : " << status          << "\n"
             << "  Price     : PKR " << (long long)price << "\n"
             << "  Posted    : " << postDate         << "\n"
             << "  Views     : " << viewCount        << "\n"
             << "  Featured  : " << (isFeatured ? "Yes" : "No") << "\n";
        vehicle.displayFullSpecs();
    }

    void activate()    { status = "Active"; totalActiveListings++; }
    void deactivate()  { if (status == "Active") totalActiveListings--; status = "Removed"; }
    void incrementViewCount() { viewCount++; }
};
int CarListing::totalActiveListings = 0;
int CarListing::nextID              = 0;


class SearchFilter {
private:
    string brand;
    string model;
    double minPrice;
    double maxPrice;
    int minYear;
    int maxYear;
    int maxMileage;

    // Q. const: max results per search is a system limit fixed for all filters
    const int MAX_RESULTS;

public:
    // Q.: Used when user starts a fresh search with no criteria set yet
    SearchFilter()
        : brand(""), model(""), minPrice(0), maxPrice(99999999.0),
          minYear(1990), maxYear(2026), maxMileage(999999), MAX_RESULTS(50) {}

    // Q.: Used when a saved alert or preset filter is loaded all at once
    SearchFilter(string br, string mdl, double minP, double maxP,
                 int minY, int maxY, int maxMil)
        : brand(br), model(mdl), minPrice(minP), maxPrice(maxP),
          minYear(minY), maxYear(maxY), maxMileage(maxMil), MAX_RESULTS(50) {}

    //Q.: Used when duplicating a saved filter to create a new variant
    SearchFilter(const SearchFilter& sf)
        : brand(sf.brand), model(sf.model), minPrice(sf.minPrice),
          maxPrice(sf.maxPrice), minYear(sf.minYear), maxYear(sf.maxYear),
          maxMileage(sf.maxMileage), MAX_RESULTS(sf.MAX_RESULTS) {}


    SearchFilter& operator=(const SearchFilter& sf) {
        if (this != &sf) {
            brand      = sf.brand;
            model      = sf.model;
            minPrice   = sf.minPrice;
            maxPrice   = sf.maxPrice;
            minYear    = sf.minYear;
            maxYear    = sf.maxYear;
            maxMileage = sf.maxMileage;
        }
        return *this;
    }
    void setBrand(string b)                  { brand = b; }
    void setModel(string m)                  { model = m; }
    void setPriceRange(double mn, double mx) { minPrice = mn; maxPrice = mx; }
    void setYearRange(int mn, int mx)        { minYear = mn; maxYear = mx; }
    void setMaxMileage(int m)                { maxMileage = m; }


    
    int applyFilter(CarListing listings[], int size) const {
        int count = 0;
        cout << "\n Search Results\n";
        for (int i = 0; i < size && count < MAX_RESULTS; i++) {
            if (listings[i].getStatus() != "Active") continue;
            Vehicle v = listings[i].getVehicle();
            bool ok =
                (brand.empty() || v.getMake()  == brand) &&
                (model.empty() || v.getModel() == model) &&
                listings[i].getPrice() >= minPrice &&
                listings[i].getPrice() <= maxPrice &&
                v.getYear()    >= minYear    &&
                v.getYear()    <= maxYear    &&
                v.getMileage() <= maxMileage;
            if (ok) { listings[i].displayListing(); count++; }
        }
        if (count == 0) cout << "  No listings match your criteria.\n";
        cout << "  Total results: " << count << "\n";
        return count;
    }

    void resetFilter() {
        brand = ""; model = "";
        minPrice = 0; maxPrice = 99999999.0;
        minYear = 1990; maxYear = 2026; maxMileage = 999999;
        cout << "  Filter reset to defaults.\n";
    }

    
    void displayActiveFilters() const {
        cout << "  Brand  : " << (brand.empty() ? "Any" : brand) << "\n"
             << "  Model  : " << (model.empty() ? "Any" : model) << "\n"
             << "  Min Price : PKR " << (long long)minPrice << "\n"
             << "  Max Price : PKR " << (maxPrice >= 99999999.0 ? "Any" : intToStr((long long)maxPrice)) << "\n"
             << "  Year   : " << minYear << " - " << maxYear << "\n"
             << "  Max KM : " << (maxMileage >= 999999 ? "Any" : intToStr(maxMileage)) << "\n";
    }

    
    void saveFilter() const {
        cout << "  Filter saved as a search alert. You'll be notified of matches.\n";
    }
};


class Message {
private:
    int    messageID;
    int    senderID;
    int    receiverID;
    string content;
    string timestamp;
    bool   isRead;

    // Q. static: auto-incrementing ID must be shared across all Message objects
    static int nextMsgID;

public:
    // Q.: Creates an empty message placeholder
    Message()
        : messageID(++nextMsgID), senderID(0), receiverID(0),
          content(""), timestamp("2026-01-01 00:00"), isRead(false) {}

    // Q.: Used when a buyer actually sends a message with full details
    Message(int sender, int receiver, string msg, string time)
        : messageID(++nextMsgID), senderID(sender), receiverID(receiver),
          content(msg), timestamp(time), isRead(false) {}

    // Q.: Used when forwarding or archiving a message thread
    Message(const Message& m)
        : messageID(m.messageID), senderID(m.senderID),
          receiverID(m.receiverID), content(m.content),
          timestamp(m.timestamp), isRead(m.isRead) {}

    int getMessageID()  const { return messageID; }
    bool getIsRead()     const { return isRead; }
    int getSenderID()   const { return senderID; }
    int getReceiverID() const { return receiverID; }
    string getContent()    const { return content; }

    void setContent(string c) { content = c; }

    void sendMessage() const {
        cout << "  [MSG] Message #" << messageID
             << " sent  (User " << senderID
             << "  ->  User " << receiverID << ")\n";
    }

    void deleteMessage() {
        content = "[Deleted]";
        cout << "  Message #" << messageID << " deleted.\n";
    }

    void displayMessage() const {
        cout << "   Message #" << messageID << "\n"
             << "    From    : User " << senderID   << "\n"
             << "   To      : User " << receiverID << "\n"
             << "   Time    : " << timestamp        << "\n"
             << "    Status  : " << (isRead ? "Read" : "Unread") << "\n"
             << "    Content : " << content          << "\n";
    }

    void markAsRead() {
        isRead = true;
        cout << "  Message #" << messageID << " marked as read.\n";
    }
};
int Message::nextMsgID = 0;

class User {
protected:
    int    userID;
    string name;
    string email;
    string phone;
    string city;
    string role;    

    // Q.static: auto-incrementing user ID must be shared across
    static int nextUserID;

public:
    // Q: Allows creating a temporary guest user without full details
    User() : userID(++nextUserID), name("Guest"), email(""),
             phone(""), city("Karachi"), role("Buyer") {}

    // Q. Main constructor - used when registering a real user
    User(string nm, string em, string ph, string ct, string rl)
        : userID(++nextUserID), name(nm), email(em),
          phone(ph), city(ct), role(rl) {}

    //Q. Used when cloning a user profile for session management
    User(const User& u)
        : userID(u.userID), name(u.name), email(u.email),
          phone(u.phone), city(u.city), role(u.role) {}

    int    getUserID() const { return userID; }
    string getName()   const { return name; }
    string getRole()   const { return role; }
    string getEmail()  const { return email; }
    string getCity()   const { return city; }
    string getPhone()  const { return phone; }

    void setPhone(string p) { phone = p; }
    void setCity(string c)  { city  = c; }
    void setEmail(string e) { email = e; }

    // Q.static: total user count is a platform-level statistic,
    static int getTotalUsers() { return nextUserID; }


    virtual void registerUser() {
        cout << "  User registered: " << name
             << " [" << role << "] ID=" << userID << "\n";
    }

    virtual bool login(string em, string /*pass*/) {
        if (em == email) {
            cout << "  " << name << " logged in successfully.\n";
            return true;
        }
        cout << "  Login failed for " << em << ".\n";
        return false;
    }

    virtual void updateProfile(string newPhone, string newCity) {
        phone = newPhone; city = newCity;
        cout << "  " << name << "'s profile updated.\n";
    }

    virtual void deleteAccount() {
        cout << "  Account of " << name
             << " (ID=" << userID << ") deleted.\n";
    }

    virtual void displayProfile() const {
        cout << "\n  User Profile \n"
             << "  ID    : " << userID << "\n"
             << "  Name  : " << name   << "\n"
             << "  Email : " << email  << "\n"
             << "  Phone : " << phone  << "\n"
             << "  City  : " << city   << "\n"
             << "  Role  : " << role   << "\n";
    }

    virtual ~User() {}
};
int User::nextUserID = 0;


  //  AGGREGATION: Buyer stores IDs of saved CarListings.
class Buyer : public User {
private:
    int    savedListingIDs[20];   
    int    savedCount;
    string alertKeyword;          
    int    totalMessagesSent;     
    bool   isPremiumMember;      

public:
    // Q Creates a basic buyer with no saved items - used for guest accounts
    Buyer() : User(), savedCount(0), alertKeyword(""),
              totalMessagesSent(0), isPremiumMember(false) {
        role = "Buyer";
    }

    // Q Full registration - all personal details provided at signup
    Buyer(string nm, string em, string ph, string ct)
        : User(nm, em, ph, ct, "Buyer"), savedCount(0),
          alertKeyword(""), totalMessagesSent(0), isPremiumMember(false) {}

    // Q Used when duplicating a buyer session or creating a backup profile
    Buyer(const Buyer& b)
        : User(b), savedCount(b.savedCount), alertKeyword(b.alertKeyword),
          totalMessagesSent(b.totalMessagesSent),
          isPremiumMember(b.isPremiumMember) {
        for (int i = 0; i < savedCount; i++)
            savedListingIDs[i] = b.savedListingIDs[i];
    }

    int  getSavedCount()        const { return savedCount; }
    bool getIsPremiumMember()   const { return isPremiumMember; }
    int  getTotalMessagesSent() const { return totalMessagesSent; }

    void setIsPremiumMember(bool val) { isPremiumMember = val; }
    void setAlertKeyword(string kw)   { alertKeyword = kw; }


    void saveFavorite(int listingID) {
        if (savedCount >= 20) { cout << "  Favorites list full.\n"; return; }
        savedListingIDs[savedCount++] = listingID;
        cout << "  Listing #" << listingID
             << " saved to favorites by " << name << ".\n";
    }

    void removeFavorite(int listingID) {
        for (int i = 0; i < savedCount; i++) {
            if (savedListingIDs[i] == listingID) {
                for (int j = i; j < savedCount - 1; j++)
                    savedListingIDs[j] = savedListingIDs[j + 1];
                savedCount--;
                cout << "  Listing #" << listingID
                     << " removed from " << name << "'s favorites.\n";
                return;
            }
        }
        cout << "  Listing #" << listingID << " not found in favorites.\n";
    }

    void sendMessage(int sellerID, string content, string time) {
        Message m(userID, sellerID, content, time);
        m.sendMessage();
        m.displayMessage();
        totalMessagesSent++;
    }

    void setSearchAlert(string keyword) {
        alertKeyword = keyword;
        cout << "  Search alert set for: \"" << keyword << "\"\n";
    }

    
    void displayFavorites() const {
        cout << "\n  Saved Favorites for " << name << ":\n";
        if (savedCount == 0) { cout << "    (none)\n"; return; }
        for (int i = 0; i < savedCount; i++)
            cout << "    Listing #" << savedListingIDs[i] << "\n";
    }

    void registerUser() {
        cout << "  Buyer registered: " << name << " | ID=" << userID << "\n";
    }

    void displayProfile() const {
        User::displayProfile();
        cout << "  Saved  : " << savedCount         << " listings\n"
             << "  Msgs   : " << totalMessagesSent  << " sent\n"
             << "  Premium: " << (isPremiumMember ? "Yes" : "No") << "\n";
    }
};

class Seller : public User {
private:
    double sellerRating;      
    int    totalListings;
    bool   isVerified;
    int    myListingIDs[50];   
    int    listingCount;

public:
    //Q. Allows creating a Seller profile before verification
    Seller() : User(), sellerRating(0.0), totalListings(0),
        isVerified(false), listingCount(0) { role = "Seller"; }

    // Q. Full seller registration at signup
    Seller(string nm, string em, string ph, string ct)
        : User(nm, em, ph, ct, "Seller"), sellerRating(0.0),
          totalListings(0), isVerified(false), listingCount(0) {}

    // Q. Used when merging or duplicating a seller account
    Seller(const Seller& s)
        : User(s), sellerRating(s.sellerRating), totalListings(s.totalListings),
          isVerified(s.isVerified), listingCount(s.listingCount) {
        for (int i = 0; i < listingCount; i++)
            myListingIDs[i] = s.myListingIDs[i];
    }

    double getRating()       const { return sellerRating; }
    bool   getIsVerified()   const { return isVerified; }
    int    getListingCount() const { return listingCount; }
    int    getTotalListings()const { return totalListings; }

    void setRating(double r)   { if (r >= 0.0 && r <= 5.0) sellerRating = r; }
    void setIsVerified(bool v) { isVerified = v; }


    void postListing(CarListing& listing) {
        listing.submitForApproval();
        myListingIDs[listingCount++] = listing.getListingID();
        totalListings++;
        cout << "  Seller " << name << " posted Listing #"
             << listing.getListingID() << ".\n";
    }

    void updateListing(CarListing& listing, double newPrice) {
        listing.setPrice(newPrice);
        cout << "  Listing #" << listing.getListingID()
             << " price updated to PKR " << (long long)newPrice << ".\n";
    }

    void deleteListing(CarListing& listing) {
        listing.deactivate();
        if (totalListings > 0) totalListings--;
        cout << "  Seller " << name << " deleted Listing #"
             << listing.getListingID() << ".\n";
    }

    
    void viewSellerStats() const {
        cout << "\n   Seller Stats: " << name << "\n"
             << "  Rating    : " << sellerRating << " out of 5\n"
             << "  Total Ads : " << totalListings << "\n"
             << "  Verified  : " << (isVerified ? "Yes" : "No") << "\n";
    }

    void registerUser() {
        cout << "  Seller registered: " << name << " | ID=" << userID << "\n";
    }

    void displayProfile() const {
        User::displayProfile();
        cout << "  Rating : " << sellerRating << " out of 5\n"
             << "  Ads    : " << totalListings << "\n";
    }
};


class Admin : public User {
private:
    int    adminLevel;         // 1=Junior, 2=Senior, 3=Super
    string department;
    bool   isSuperAdmin;
    int    approvedByThis;     
    string accessCode;         

    // Q. static: platform-wide approval total - same value across
    static int totalApproved;

public:
    //Q. Creates a junior admin with default access
    Admin() : User(), adminLevel(1), department("Moderation"),
        isSuperAdmin(false), approvedByThis(0), accessCode("ADMIN123") {
        role = "Admin";
    }

    // Q. Full admin registration with level and department specified
    Admin(string nm, string em, string ph, string ct, int level)
        : User(nm, em, ph, ct, "Admin"), adminLevel(level),
          department("Moderation"), isSuperAdmin(level == 3),
          approvedByThis(0), accessCode("ADMIN" + intToStr(level) + "00") {}

    // Q. Used when cloning an admin account for backup or role transfer
    Admin(const Admin& a)
        : User(a), adminLevel(a.adminLevel), department(a.department),
          isSuperAdmin(a.isSuperAdmin), approvedByThis(a.approvedByThis),
          accessCode(a.accessCode) {}

    int    getAdminLevel()      const { return adminLevel; }
    bool   getIsSuperAdmin()    const { return isSuperAdmin; }
    int    getApprovedByThis()  const { return approvedByThis; }
    string getDepartment()      const { return department; }

    void setDepartment(string d) { department = d; }
    void setAccessCode(string c) { accessCode = c; }

    // Q. static: platform-wide total is class-level data, not per-admin
    static int getTotalApproved() { return totalApproved; }


    void approveListing(CarListing& listing) {
        if (listing.getStatus() == "Pending") {
            listing.activate();
            approvedByThis++;
            totalApproved++;
            cout << "  Admin " << name << " APPROVED Listing #"
                 << listing.getListingID() << ". [Total approved: "
                 << totalApproved << "]\n";
        } else {
            cout << "  Listing #" << listing.getListingID()
                 << " cannot be approved (status: "
                 << listing.getStatus() << ").\n";
        }
    }

    void removeListing(CarListing& listing) {
        listing.deactivate();
        cout << "  Admin " << name << " REMOVED Listing #"
             << listing.getListingID() << ".\n";
    }

    void banUser(User& user) {
        cout << "  Admin " << name << " BANNED user: "
             << user.getName() << " (ID=" << user.getUserID() << ").\n";
    }

    
    void displayAdminStats() const {
        cout << "\n  -- Admin Stats: " << name << "\n"
             << "  Level      : " << adminLevel            << "\n"
             << "  Department : " << department            << "\n"
             << "  Approved   : " << approvedByThis << " (by this admin)\n"
             << "  Platform   : " << totalApproved  << " total approved\n"
             << "  Super Admin: " << (isSuperAdmin ? "Yes" : "No") << "\n";
    }

    void registerUser() {
        cout << "  Admin registered: " << name
             << " | Level=" << adminLevel
             << " | ID=" << userID << "\n";
    }

    void displayProfile() const {
        User::displayProfile();
        cout << "  Level  : " << adminLevel  << "\n"
             << "  Dept   : " << department  << "\n";
    }
};
int Admin::totalApproved = 0;


//  Q. Required by assignment - "constant pointer" means a pointer
void demonstrateConstantPointer() {
    static int platformVersion = 1;
    // Constant pointer: ptr always points to platformVersion, cannot be redirected
    int* const ptr = &platformVersion;
    *ptr = 2;   
    cout << "  Platform version (via const ptr): " << *ptr << "\n";
}


void section(const string& title) {
    cout<< "  " << title << "\n";
        
}


int main() {

    section("1. REGISTER USERS (polymorphic registerUser)");
    Buyer  buyer1("ESHAL ALI",      "eshalali@gmail.com",       "03351002255", "Karachi");
    Buyer  buyer2("DANIYA",     "daniya@gmail.com",      "0311235321", "Lahore");
    Seller seller1("DUA",  "dua@gmail.com",     "03339631283", "Karachi");
    Seller seller2("RIDA", "rida@gmail.com",     "03452122334", "Islamabad");
    Admin  admin1("HOORIA",   "hooria@pakwheels.com", "0302100001", "Karachi", 3);

    User* users[] = { &buyer1, &buyer2, &seller1, &seller2, &admin1 };
    for (int i = 0; i < 5; i++) users[i]->registerUser();
    cout << "  Total users registered: " << User::getTotalUsers() << "\n";


    section("2. CREATE ENGINES & VEHICLES");
    Engine e1("Automatic", 1800, 139, 173, "Petrol");
    Engine e2("Manual",    1000,  67,  92, "Petrol");
    Engine e3("Automatic", 2000, 152, 200, "Hybrid");
    Engine e4("Manual",    1300,  94, 118, "Petrol");

    Vehicle v1("Toyota", "Corolla", 2022, 35000, "Pearl White", "Sedan",     e1);
    Vehicle v2("Suzuki", "Alto",    2021, 28000, "Solid Red",   "Hatchback", e2);
    Vehicle v3("Honda",  "Vezel",   2023, 15000, "Grey",        "SUV",       e3);
    Vehicle v4("Toyota", "Yaris",   2020, 55000, "Silver",      "Sedan",     e4);

    cout << "\n  -- Toyota Corolla Full Specs --\n";
    v1.displayFullSpecs();
    cout << "\n  Engine validation (Alto)  : "
         << (e2.validateEngineData() ? "VALID" : "INVALID") << "\n"
         << "  Alto fuel efficiency      : "
         << e2.calculateFuelEfficiency() << " km/l\n"
         << "  Vezel (Hybrid) efficiency : "
         << e3.calculateFuelEfficiency() << " km/l\n"
         << "  Vezel high-performance?   : "
         << (e3.isHighPerformance() ? "Yes" : "No") << "\n";

    cout << "\n  -- Vehicle copy constructor demo --\n";
    Vehicle v1_copy(v1);   // copy constructor
    cout << "  Copied vehicle make: " << v1_copy.getMake()
         << " " << v1_copy.getModel() << "\n";


    section("3. ADD VEHICLE LISTINGS  [Array of Objects]");
    CarListing listings[10];   

    listings[0] = CarListing(3800000, "2026-02-01", v1);
    listings[1] = CarListing(1650000, "2026-02-05", v2);
    listings[2] = CarListing(5200000, "2026-02-10", v3);
    listings[3] = CarListing(2100000, "2026-02-12", v4);

    seller1.postListing(listings[0]);
    seller1.postListing(listings[1]);
    seller2.postListing(listings[2]);
    seller2.postListing(listings[3]);


    section("4. ADMIN APPROVES LISTINGS");
    admin1.approveListing(listings[0]);
    admin1.approveListing(listings[1]);
    admin1.approveListing(listings[2]);
    admin1.approveListing(listings[3]);

    cout << "\n  [Static members]\n"
         << "  Platform active listings : "
         << CarListing::getTotalActiveListings() << "\n"
         << "  Platform total approved  : "
         << Admin::getTotalApproved()            << "\n"
         << "  Total users              : "
         << User::getTotalUsers()                << "\n"
         << "  Total inspections so far : "
         << InspectionReport::getTotalInspections() << "\n";


    section("5. UPDATE LISTINGS");
    cout << "  Before price update: PKR " << (long long)listings[0].getPrice() << "\n";
    seller1.updateListing(listings[0], 3650000.0);
    cout << "  After  price update: PKR " << (long long)listings[0].getPrice() << "\n";

    Vehicle updated = listings[1].getVehicle();
    updated.setColor("Ocean Blue");
    listings[1].setVehicle(updated);
    cout << "  Alto colour updated to: "
         << listings[1].getVehicle().getColor() << "\n";


    section("6. SEARCH & FILTER VEHICLES");

    cout << "\n  [Filter 1: Toyota only - by brand]\n";
    SearchFilter f1;
    f1.setBrand("Toyota");
    f1.displayActiveFilters();
    f1.applyFilter(listings, 4);

    cout << "\n  [Filter 2: Price range PKR 1M - 3M]\n";
    SearchFilter f2;
    f2.setPriceRange(1000000, 3000000);
    f2.displayActiveFilters();
    f2.applyFilter(listings, 4);

    cout << "\n  [Filter 3: Year 2022+, under 20,000 km]\n";
    SearchFilter f3("", "", 0, 99999999.0, 2022, 2026, 20000);
    f3.displayActiveFilters();
    f3.applyFilter(listings, 4);

    cout << "\n  [Filter 4: Honda Vezel specifically]\n";
    SearchFilter f4("Honda", "Vezel", 0, 99999999.0, 1990, 2026, 999999);
    f4.displayActiveFilters();
    f4.applyFilter(listings, 4);

    f1.saveFilter();

    SearchFilter f1_copy(f1);
    cout << "\n  Copied filter brand: ";
    f1_copy.displayActiveFilters();


    section("7. BUYER SAVES FAVORITES  [Aggregation]");
    buyer1.saveFavorite(listings[0].getListingID());
    buyer1.saveFavorite(listings[2].getListingID());
    buyer2.saveFavorite(listings[1].getListingID());
    buyer2.saveFavorite(listings[3].getListingID());

    buyer1.displayFavorites();
    buyer2.displayFavorites();

    buyer1.removeFavorite(listings[0].getListingID());
    cout << "\n  After removing Corolla from Ali's favorites:\n";
    buyer1.displayFavorites();

    buyer1.setSearchAlert("Toyota Corolla 2022 Karachi under 4M");


    section("8. BUYER SENDS MESSAGES TO SELLER");
    buyer1.sendMessage(seller1.getUserID(),
        "Hello! Is the Corolla still available? Can we negotiate?",
        "2026-02-20 14:35");

    buyer2.sendMessage(seller2.getUserID(),
        "Hi! What is the last price for the Vezel?",
        "2026-02-20 15:00");

    buyer1.sendMessage(seller1.getUserID(),
        "I can pay PKR 3,500,000 cash. Is that okay?",
        "2026-02-20 14:42");


    section("9. INSPECTION REPORTS  [Array of Objects]");
    InspectionReport reports[3];   

    reports[0] = InspectionReport(101, "allauddin", "2026-02-18", 85, 78, 90);
    reports[1] = InspectionReport(102, "aazil",    "2026-02-19", 55, 60, 72);
    reports[2] = InspectionReport(103, "jahangir",   "2026-02-20", 70, 75, 80);

    reports[0].generateReport();
    reports[0].updateCheckpoint("body", 88);
    cout << "  After updating body score:\n";
    reports[0].displayReport();

    cout << "\n";
    reports[1].generateReport();

    cout << "\n";
    reports[2].generateReport();

    InspectionReport rep_copy(reports[0]);
    cout << "\n  Copied report isPassed: "
         << (rep_copy.getPassed() ? "Yes" : "No") << "\n";

    cout << "\n  [Static] Total inspections on platform: "
         << InspectionReport::getTotalInspections() << "\n";


    section("10. DELETE LISTING (Seller removes own ad)");
    seller1.deleteListing(listings[1]);
    cout << "  Active listings now: "
         << CarListing::getTotalActiveListings() << "\n";


    section("11. ADMIN REMOVES LISTING (policy violation)");
    admin1.removeListing(listings[3]);
    cout << "  Active listings now: "
         << CarListing::getTotalActiveListings() << "\n";

    admin1.banUser(buyer2);


    section("12. MARK CAR AS SOLD");
    listings[0].markAsSold();
    cout << "  Active listings now: "
         << CarListing::getTotalActiveListings() << "\n";


    section("13. FEATURE A LISTING + VIEW COUNT");
    listings[2].featureListing();
    listings[2].incrementViewCount();
    listings[2].incrementViewCount();
    listings[2].incrementViewCount();
    listings[2].displayListing();


    section("14. VEHICLE COMPARISON & DEPRECIATION");
    cout << "  Corolla (2022, 35k km) better than Yaris (2020, 55k km)? "
         << (v1.compareWith(v4) ? "Yes" : "No") << "\n"
         << "  Corolla depreciation: "
         << v1.calculateDepreciation() * 100 << "% value lost\n"
         << "  Yaris   depreciation: "
         << v4.calculateDepreciation() * 100 << "% value lost\n"
         << "  Corolla is valid listing? "
         << (v1.validateDetails() ? "Yes" : "No") << "\n";


    section("15. CONSTANT POINTER DEMO");
    demonstrateConstantPointer();


    section("16. FINAL PLATFORM STATS");
    seller1.setRating(4.5);
    seller1.setIsVerified(true);
    seller2.setRating(3.8);
    seller2.setIsVerified(false);
    seller1.viewSellerStats();
    seller2.viewSellerStats();
    admin1.displayAdminStats();

    cout << "\n  [Polymorphic displayProfile() calls]\n";
    users[0]->displayProfile();   // Buyer profile
    users[2]->displayProfile();   // Seller profile
    users[4]->displayProfile();   // Admin profile

    cout << "\n\n=== PakWheels Marketplace System - Demo Complete ===\n";
    return 0;
}
