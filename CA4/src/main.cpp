#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <list>
#include <algorithm>
#include <exception>
#include <sstream>
using namespace std;

const char FILE_NAME[] = "farmers.dat";
const char BACKUP_FILE[] = "farmers_backup.dat";
const char CSV_FILE[] = "farmers_export.csv";
const int MAX = 50;

struct FarmerRecord
{
    int farmerId;
    char name[50];
    char village[50];
    double landArea;
    char cropType[40];
    char waterSource[30];
    char turnDate[20];
    int startHour;
    int durationHours;
    char status;
};

class DataException : public exception
{
    string msg;
public:
    DataException(string m)
    {
        msg = m;
    }

    const char* what() const throw()
    {
        return msg.c_str();
    }
};

template <class T>
class ReportBox
{
    T value;
public:
    ReportBox(T v)
    {
        value = v;
    }

    T getValue() const
    {
        return value;
    }
};

template <class T>
void showTotal(const T& data, const string& title)
{
    cout << title << data.size() << "\n";
}

class Farmer
{
protected:
    int farmerId;
    string name, village, cropType, waterSource, turnDate;
    double landArea;
    int startHour, durationHours;
    char status;
    static int farmerCount;

    void copyText(char* dest, const string& src, int size) const
    {
        strncpy(dest, src.c_str(), size - 1);
        dest[size - 1] = '\0';
    }

public:
    Farmer()
    {
        farmerId = 0;
        name = "";
        village = "";
        landArea = 0;
        cropType = "";
        waterSource = "";
        turnDate = "";
        startHour = 0;
        durationHours = 0;
        status = 'N';
    }

    Farmer(int id, string n, string v, double area, string crop,
           string source, string date, int hour, int duration, char st)
    {
        this->farmerId = id;
        this->name = n;
        this->village = v;
        this->landArea = area;
        this->cropType = crop;
        this->waterSource = source;
        this->turnDate = date;
        this->startHour = hour;
        this->durationHours = duration;
        this->status = st;
    }

    Farmer(const Farmer& f)
    {
        farmerId = f.farmerId;
        name = f.name;
        village = f.village;
        landArea = f.landArea;
        cropType = f.cropType;
        waterSource = f.waterSource;
        turnDate = f.turnDate;
        startHour = f.startHour;
        durationHours = f.durationHours;
        status = f.status;
    }

    virtual ~Farmer()
    {
    }

    inline int getFarmerId() const
    {
        return farmerId;
    }

    static int getFarmerCount()
    {
        return farmerCount;
    }

    static void setFarmerCount(int n)
    {
        farmerCount = n;
    }

    static void addFarmerCount()
    {
        farmerCount++;
    }

    virtual string getCategory() const
    {
        return "General Irrigation Farmer";
    }

    virtual void displayDetails() const
    {
        cout << "\nFarmer ID: " << farmerId
             << "\nName: " << name
             << "\nVillage: " << village
             << "\nLand Area: " << landArea << " acres"
             << "\nCrop Type: " << cropType
             << "\nWater Source: " << waterSource
             << "\nIrrigation Date: " << turnDate
             << "\nStarting Hour: " << startHour << ":00"
             << "\nDuration: " << durationHours << " hours"
             << "\nStatus: " << status
             << "\nFarmer Category: " << getCategory() << "\n";
    }

    bool isValid() const
    {
        return farmerId > 0 && !name.empty() && !village.empty() &&
               landArea > 0 && !cropType.empty() && !waterSource.empty() &&
               !turnDate.empty() && startHour >= 0 && startHour < 24 &&
               durationHours > 0 && durationHours <= 24 &&
               startHour + durationHours <= 24 && status == 'A';
    }

    FarmerRecord toRecord() const
    {
        FarmerRecord r = {};
        r.farmerId = farmerId;
        copyText(r.name, name, 50);
        copyText(r.village, village, 50);
        r.landArea = landArea;
        copyText(r.cropType, cropType, 40);
        copyText(r.waterSource, waterSource, 30);
        copyText(r.turnDate, turnDate, 20);
        r.startHour = startHour;
        r.durationHours = durationHours;
        r.status = status;
        return r;
    }

    void fromRecord(const FarmerRecord& r)
    {
        farmerId = r.farmerId;
        name = r.name;
        village = r.village;
        landArea = r.landArea;
        cropType = r.cropType;
        waterSource = r.waterSource;
        turnDate = r.turnDate;
        startHour = r.startHour;
        durationHours = r.durationHours;
        status = r.status;
    }

    void setFarmerId(int id)
    {
        farmerId = id;
    }

    operator double() const
    {
        return landArea;
    }

    friend void showFarmerSummary(const Farmer& f);
    friend ostream& operator<<(ostream& out, const Farmer& f);
    friend istream& operator>>(istream& in, Farmer& f);
    friend bool operator==(const Farmer& a, const Farmer& b);
    friend bool operator<(const Farmer& a, const Farmer& b);
    friend bool operator>(const Farmer& a, const Farmer& b);
};

class CanalFarmer : public Farmer
{
public:
    CanalFarmer() : Farmer()
    {
        waterSource = "Canal";
    }

    CanalFarmer(const Farmer& f) : Farmer(f)
    {
    }

    string getCategory() const
    {
        return "Canal Irrigation Farmer";
    }
};

class WellFarmer : public Farmer
{
public:
    WellFarmer() : Farmer()
    {
        waterSource = "Well";
    }

    WellFarmer(const Farmer& f) : Farmer(f)
    {
    }

    string getCategory() const
    {
        return "Well Irrigation Farmer";
    }
};

int Farmer::farmerCount = 0;

void showFarmerSummary(const Farmer& f)
{
    cout << "\n--- Farmer Summary ---"
         << "\nFarmer ID: " << f.farmerId
         << "\nName: " << f.name
         << "\nVillage: " << f.village
         << "\nWater Source: " << f.waterSource
         << "\nCategory: " << f.getCategory() << "\n";
}

ostream& operator<<(ostream& out, const Farmer& f)
{
    out << "Farmer ID: " << f.farmerId
        << "\nName: " << f.name
        << "\nVillage: " << f.village
        << "\nWater Source: " << f.waterSource
        << "\nCategory: " << f.getCategory();
    return out;
}

istream& operator>>(istream& in, Farmer& f)
{
    cout << "Enter farmer name: ";
    getline(in >> ws, f.name);
    cout << "Enter village name: ";
    getline(in, f.village);
    cout << "Enter land area in acres: ";
    if (!(in >> f.landArea))
        return in;
    cout << "Enter crop type: ";
    getline(in >> ws, f.cropType);
    cout << "Enter water source (Canal/Well): ";
    getline(in, f.waterSource);
    cout << "Enter irrigation date (DD-MM-YYYY): ";
    getline(in, f.turnDate);
    cout << "Enter starting hour (0-23): ";
    if (!(in >> f.startHour))
        return in;
    cout << "Enter duration in hours: ";
    if (!(in >> f.durationHours))
        return in;
    f.status = 'A';
    return in;
}

bool operator==(const Farmer& a, const Farmer& b)
{
    return a.farmerId == b.farmerId;
}

bool operator<(const Farmer& a, const Farmer& b)
{
    return a.farmerId < b.farmerId;
}

bool operator>(const Farmer& a, const Farmer& b)
{
    return a.landArea > b.landArea;
}

string lowerText(string value)
{
    for (int i = 0; value[i]; i++)
    {
        if (value[i] >= 'A' && value[i] <= 'Z')
            value[i] = value[i] + 32;
    }
    return value;
}

Farmer* makeFarmer(const FarmerRecord& r)
{
    string source = lowerText(r.waterSource);
    Farmer* p = 0;

    if (source == "canal")
        p = new CanalFarmer();
    else if (source == "well")
        p = new WellFarmer();
    else
        p = new Farmer();

    p->fromRecord(r);
    return p;
}

void readDetails(string& name, string& village, double& area,
                 string& crop, string& source, string& date,
                 int& hour, int& duration)
{
    cin.ignore(1000, '\n');
    cout << "Enter farmer name: ";
    getline(cin, name);
    cout << "Enter village name: ";
    getline(cin, village);
    cout << "Enter land area in acres: ";
    while (!(cin >> area) || area <= 0)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Enter a valid positive land area: ";
    }
    cin.ignore(1000, '\n');
    cout << "Enter crop type: ";
    getline(cin, crop);
    cout << "Enter water source (Canal/Well): ";
    getline(cin, source);
    cout << "Enter irrigation date (DD-MM-YYYY): ";
    getline(cin, date);
    cout << "Enter starting hour (0-23): ";
    while (!(cin >> hour) || hour < 0 || hour > 23)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Enter a valid starting hour (0-23): ";
    }
    cout << "Enter duration in hours: ";
    while (!(cin >> duration) || duration <= 0 || duration > 24 ||
           hour + duration > 24)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Enter a valid duration that ends by hour 24: ";
    }
}

vector<FarmerRecord> loadRecords()
{
    vector<FarmerRecord> records;
    fstream file(FILE_NAME, ios::in | ios::binary);

    if (!file)
        return records;

    FarmerRecord r;
    while (file.read(reinterpret_cast<char*>(&r), sizeof(r)))
        records.push_back(r);

    if (!file.eof())
        throw DataException("Data file could not be read completely.");

    file.close();
    return records;
}

bool createBackup()
{
    ifstream in(FILE_NAME, ios::binary);
    if (!in)
        return true;

    ofstream out(BACKUP_FILE, ios::binary);
    if (!out)
        return false;

    char buffer[4096];
    while (in.read(buffer, sizeof(buffer)) || in.gcount() > 0)
        out.write(buffer, in.gcount());

    bool ok = in.eof() && out.good();
    in.close();
    out.close();
    return ok;
}

void saveAll(const vector<FarmerRecord>& records)
{
    if (!createBackup())
        throw DataException("Could not create the backup file. Data was not changed.");

    ofstream file(FILE_NAME, ios::out | ios::binary | ios::trunc);
    if (!file)
        throw DataException("Could not open farmers.dat for saving.");

    for (size_t i = 0; i < records.size(); i++)
    {
        file.write(reinterpret_cast<const char*>(&records[i]), sizeof(FarmerRecord));
        if (!file.good())
        {
            file.close();
            throw DataException("A record could not be written to farmers.dat.");
        }
    }
    file.close();
    Farmer::setFarmerCount(static_cast<int>(records.size()));
}

template <class T>
typename vector<T>::iterator findById(vector<T>& records, int id)
{
    return find_if(records.begin(), records.end(),
        [id](const T& r) { return r.farmerId == id; });
}

template <class T>
int countSource(const T& records, const string& source)
{
    return static_cast<int>(count_if(records.begin(), records.end(),
        [&source](const FarmerRecord& r)
        {
            return lowerText(r.waterSource) == lowerText(source);
        }));
}

void displayRecord(const FarmerRecord& r)
{
    Farmer* p = makeFarmer(r);
    p->displayDetails();
    delete p;
}

void displayAll()
{
    vector<FarmerRecord> records = loadRecords();
    if (records.empty())
    {
        cout << "No farmer records found.\n";
        return;
    }

    sort(records.begin(), records.end(),
        [](const FarmerRecord& a, const FarmerRecord& b)
        {
            return a.farmerId < b.farmerId;
        });

    cout << "\n--- ALL FARMERS (SORTED BY ID) ---\n";
    for (size_t i = 0; i < records.size(); i++)
        displayRecord(records[i]);

    showTotal(records, "Total records displayed: ");
}

void searchFarmer(int id)
{
    vector<FarmerRecord> records = loadRecords();
    vector<FarmerRecord>::iterator it = findById(records, id);

    if (it == records.end())
        throw DataException("Farmer ID not found.");

    displayRecord(*it);
}

void registerFarmer()
{
    vector<FarmerRecord> records = loadRecords();

    if (records.size() >= MAX)
        throw DataException("Maximum capacity of 50 farmers reached.");

    int id;
    cout << "Enter unique Farmer ID: ";
    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw DataException("Farmer ID must be numeric.");
    }

    if (id <= 0)
        throw DataException("Farmer ID must be positive.");

    if (findById(records, id) != records.end())
        throw DataException("Farmer ID already exists.");

    string name, village, crop, source, date;
    double area = 0;
    int hour = 0, duration = 0;
    readDetails(name, village, area, crop, source, date, hour, duration);

    Farmer temp(id, name, village, area, crop, source, date, hour, duration, 'A');
    if (!temp.isValid())
        throw DataException("Invalid farmer details.");

    Farmer* p = 0;
    if (lowerText(source) == "canal")
        p = new CanalFarmer(temp);
    else if (lowerText(source) == "well")
        p = new WellFarmer(temp);
    else
        throw DataException("Water source must be Canal or Well.");

    FarmerRecord r = p->toRecord();
    records.push_back(r);
    delete p;

    saveAll(records);
    cout << "Farmer registered successfully.\n";
}

void updateFarmer(int id)
{
    vector<FarmerRecord> records = loadRecords();
    vector<FarmerRecord>::iterator it = findById(records, id);

    if (it == records.end())
        throw DataException("Farmer ID not found.");

    string name, village, crop, source, date;
    double area = 0;
    int hour = 0, duration = 0;
    cout << "Enter updated details:\n";
    readDetails(name, village, area, crop, source, date, hour, duration);

    if (lowerText(it->waterSource) != lowerText(source))
        throw DataException("Water source category cannot be changed during update.");

    Farmer updated(id, name, village, area, crop, source, date, hour, duration, 'A');
    if (!updated.isValid())
        throw DataException("Updated details are invalid.");

    *it = updated.toRecord();
    saveAll(records);
    cout << "Farmer record updated successfully.\n";
}

void deleteFarmer(int id)
{
    vector<FarmerRecord> records = loadRecords();
    vector<FarmerRecord>::iterator it = findById(records, id);

    if (it == records.end())
        throw DataException("Farmer ID not found.");

    char ans;
    cout << "Confirm deletion of Farmer ID " << id << "? (Y/N): ";
    cin >> ans;

    if (ans != 'Y' && ans != 'y')
    {
        cout << "Delete cancelled. Record remains unchanged.\n";
        return;
    }

    records.erase(it);
    saveAll(records);
    cout << "Farmer deleted successfully. Backup: " << BACKUP_FILE << "\n";
}

void showStatistics()
{
    vector<FarmerRecord> records = loadRecords();
    list<FarmerRecord> farmerList(records.begin(), records.end());

    int canal = countSource(farmerList, "Canal");
    int well = countSource(farmerList, "Well");

    farmerList.sort([](const FarmerRecord& a, const FarmerRecord& b)
    {
        return a.farmerId < b.farmerId;
    });

    ReportBox<int> total(static_cast<int>(records.size()));
    cout << "\n--- FARMER STATISTICS ---\n";
    cout << "Total farmers: " << total.getValue() << "\n";
    cout << "Canal farmers: " << canal << "\n";
    cout << "Well farmers: " << well << "\n";
    cout << "Sorted list by Farmer ID:\n";

    for (list<FarmerRecord>::const_iterator it = farmerList.begin();
         it != farmerList.end(); ++it)
    {
        cout << it->farmerId << " - " << it->name
             << " (" << it->waterSource << ")\n";
    }
}

void exportCSV()
{
    vector<FarmerRecord> records = loadRecords();
    ofstream file(CSV_FILE);

    if (!file)
        throw DataException("Could not create CSV export file.");

    file << "FarmerID,Name,Village,LandArea,CropType,WaterSource,TurnDate,StartHour,DurationHours,Status\n";

    for (size_t i = 0; i < records.size(); i++)
    {
        file << records[i].farmerId << ","
             << "\"" << records[i].name << "\","
             << "\"" << records[i].village << "\","
             << records[i].landArea << ","
             << "\"" << records[i].cropType << "\","
             << "\"" << records[i].waterSource << "\","
             << "\"" << records[i].turnDate << "\","
             << records[i].startHour << ","
             << records[i].durationHours << ","
             << records[i].status << "\n";
    }

    file.close();
    if (!file.good())
        throw DataException("CSV export was not completed.");

    cout << "CSV exported successfully: " << CSV_FILE << "\n";
}

void restoreBackup()
{
    ifstream in(BACKUP_FILE, ios::binary);
    if (!in)
        throw DataException("Backup file not found.");

    ofstream out(FILE_NAME, ios::binary | ios::trunc);
    if (!out)
        throw DataException("Could not open farmers.dat for restore.");

    char buffer[4096];
    while (in.read(buffer, sizeof(buffer)) || in.gcount() > 0)
        out.write(buffer, in.gcount());

    bool ok = in.eof() && out.good();
    in.close();
    out.close();

    if (!ok)
        throw DataException("Backup restore failed.");

    vector<FarmerRecord> records = loadRecords();
    Farmer::setFarmerCount(static_cast<int>(records.size()));
    cout << "Backup restored successfully.\n";
}

void showMenu()
{
    cout << "\n========================================\n";
    cout << " RURAL IRRIGATION TURN ALLOCATION - CA4\n";
    cout << "========================================\n";
    cout << "1. Create / Register Farmer\n";
    cout << "2. Read / Display All Farmers\n";
    cout << "3. Search Farmer by ID\n";
    cout << "4. Update Farmer by ID\n";
    cout << "5. Delete Farmer by ID\n";
    cout << "6. Show Statistics (STL)\n";
    cout << "7. Export Records to CSV\n";
    cout << "8. Restore from Backup\n";
    cout << "9. Show Total Farmers\n";
    cout << "10. Exit\n";
    cout << "Enter your choice: ";
}

int main()
{
    int choice = 0, id = 0;

    try
    {
        vector<FarmerRecord> records = loadRecords();
        Farmer::setFarmerCount(static_cast<int>(records.size()));
    }
    catch (const DataException& e)
    {
        cout << "Startup error: " << e.what() << "\n";
    }

    do
    {
        showMenu();

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a numeric menu choice.\n";
            continue;
        }

        try
        {
            switch (choice)
            {
            case 1:
                registerFarmer();
                break;

            case 2:
                displayAll();
                break;

            case 3:
                cout << "Enter Farmer ID to search: ";
                if (!(cin >> id))
                    throw DataException("Farmer ID must be numeric.");
                searchFarmer(id);
                break;

            case 4:
                cout << "Enter Farmer ID to update: ";
                if (!(cin >> id))
                    throw DataException("Farmer ID must be numeric.");
                updateFarmer(id);
                break;

            case 5:
                cout << "Enter Farmer ID to delete: ";
                if (!(cin >> id))
                    throw DataException("Farmer ID must be numeric.");
                deleteFarmer(id);
                break;

            case 6:
                showStatistics();
                break;

            case 7:
                exportCSV();
                break;

            case 8:
                restoreBackup();
                break;

            case 9:
            {
                vector<FarmerRecord> current = loadRecords();
                Farmer::setFarmerCount(static_cast<int>(current.size()));
                cout << "Total registered farmers: " << Farmer::getFarmerCount() << "\n";
                break;
            }

            case 10:
                cout << "Thank you for using Rural Irrigation Turn Allocation made by Nishant Kumar!\n";
                break;

            default:
                throw DataException("Invalid choice. Select 1 to 10.");
            }
        }
        catch (const DataException& e)
        {
            cout << "Error: " << e.what() << "\n";
        }
        catch (const exception& e)
        {
            cout << "Standard error: " << e.what() << "\n";
        }
        catch (...)
        {
            cout << "Unknown error occurred.\n";
        }

    } while (choice != 10);

    return 0;
}
