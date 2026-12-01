# include <iostream>
# include <string>
# include <vector>
# include <fstream>
#include <sstream>
using namespace std;
class energyRecord{
    protected:
    int recordID;
    int installationID;
    string date;
    public:
        void displayRecordDetails(){
            cout<<"Record ID: "<<recordID<<endl;
            cout<<"Installation ID: "<<installationID<<endl;
            cout<<"Date: "<<date<<endl;
        }
        friend class fileManagement;
};
class solarInstallation{
    int installationID;
    string customerName;
    string location;
    double systemCapacity;
    int panelCount;
    string inverter;
    string commissioningDate;
    public :
        void addInstallation(){
            cout<<"=== ADD INSTALLATION ==="<<endl;
            cout<<"Enter Installation ID: ";
            cin>>installationID;
            cout<<"Enter Customer Name: ";
            cin.ignore();
            getline(cin, customerName);
            cout<<"Enter Location: ";
            getline(cin, location);
            cout<<"Enter System Capacity (kW): ";
            cin>>systemCapacity;
            cout<<"Enter Number of Panels: ";
            cin>>panelCount;
            cout<<"Enter Commissioning Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, commissioningDate);
            cout<<"Enter Inverter Type: ";
            getline(cin, inverter);
        }
        void updateInstallation(){
            cout<<"=== UPDATE INSTALLATION ==="<<endl;
            cout<<"Enter new Customer Name: ";
            cin.ignore();
            getline(cin, customerName);
            cout<<"Enter new Location: ";
            getline(cin, location);
            cout<<"Enter new System Capacity (kW): ";
            cin>>systemCapacity;
            cout<<"Enter new Number of Panels: ";
            cin>>panelCount;
            cout<<"Enter new Commissioning Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, commissioningDate);
        }
        void displayInstallation(){
            cout<<"=== INSTALLATION DETAILS ==="<<endl;
            cout<<"Installation ID: "<<installationID<<endl;
            cout<<"Customer Name: "<<customerName<<endl;
            cout<<"Location: "<<location<<endl;
            cout<<"System Capacity: "<<systemCapacity<<" kW"<<endl;
            cout<<"Number of Panels: "<<panelCount<<endl;
            cout<<"Commissioning Date: "<<commissioningDate<<endl;
            cout<<"Inverter : "<<inverter<<endl;
            
        }
        friend class fileManagement;
        
};

class battery : public energyRecord{
   int batteryID;
   double capacity;
   double currentCharge;
   string status;
    public:
        void addBattery(){
            cout<<"=== ADD BATTERY ==="<<endl;
            cout<<"Enter record ID: ";
            cin>>recordID;
            cout<<"Enter Installation ID: ";
            cin>>installationID;
            cout<<"Enter Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, date);
            cout<<"Enter Battery ID: ";
            cin>>batteryID;
            cout<<"Enter Capacity (kWh): ";
            cin>>capacity;
            cout<<"Enter Current Charge (kWh): ";
            cin>>currentCharge;
            cout<<"Enter Status (Charging/Discharging/Idle): ";
            cin.ignore();
            getline(cin, status);
            cout<<"Battery record added successfully!"<<endl;
        }
        friend class fileManagement;
};
class generation : public energyRecord {
    double unitsGenerated;
    double peakPower;
    public:
        void addGenerationRecord(){
            cout<<"=== ADD GENERATION RECORD ==="<<endl;
            cout<<"Enter record ID: ";
            cin>>recordID;
            cout<<"Enter Installation ID: ";
            cin>>installationID;
            cout<<"Enter Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, date);
            cout<<"Enter Units Generated (kWh): ";
            cin>>unitsGenerated;
            cout<<"Enter Peak Power (kW): ";
            cin>>peakPower;
            cout<<"Generation record added successfully!"<<endl;
        }
        void displayGeneration() {
            displayRecordDetails();
            cout << "Units Generated: " << unitsGenerated << " kWh" << endl;
            cout << "Peak Power: " << peakPower << " kW" << endl;
        }
        friend class fileManagement;
};
class consumption : public energyRecord{
    string loadName;
    double unitsConsumed;
    public:
        void addConsumptionRecord(){
            cout<<"=== ADD CONSUMPTION RECORD ==="<<endl;
            cout<<"Enter record ID: ";
            cin>>recordID;
            cout<<"Enter Installation ID: ";
            cin>>installationID;
            cout<<"Enter Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, date);
            cout<<"Enter Load Name: ";
            getline(cin, loadName);
            cout<<"Enter Units Consumed (kWh): ";
            cin>>unitsConsumed;
            cout<<"Consumption record added successfully!"<<endl;
        }
        friend class fileManagement;
};
class gridExchange : public energyRecord{
    double importedUnits;
    double exportedUnits;
    double importTariff;
    double exportTariff;
    public:
        void addGridExchangeRecord(){
            cout<<"=== ADD GRID EXCHANGE RECORD ==="<<endl;
            cout<<"Enter record ID: ";
            cin>>recordID;
            cout<<"Enter Installation ID: ";
            cin>>installationID;
            cout<<"Enter Date (YYYY-MM-DD): ";
            cin.ignore();
            getline(cin, date);
            cout<<"Enter Imported Units (kWh): ";
            cin>>importedUnits;
            cout<<"Enter Exported Units (kWh): ";
            cin>>exportedUnits;
            cout<<"Enter Import Tariff ($/kWh): ";
            cin>>importTariff;
            cout<<"Enter Export Tariff ($/kWh): ";
            cin>>exportTariff;
            cout<<"Grid exchange record added successfully!"<<endl;
        }
        friend class fileManagement;
};
class report{
    double totalGeneration;
    double totalConsumption;
    double totalImported;
    double totalExported;
};


class fileManagement {
public:
    void saveInstallation(vector<solarInstallation>& installations)
     {
        ofstream file("installation.txt");
        if (!file) {
            cout << "Unable to open installation file!\n";
            return;
        }
        for (auto& s : installations) {
            file << s.installationID << "|"
                 << s.customerName << "|"
                 << s.location << "|"
                 << s.systemCapacity << "|"
                 << s.panelCount << "|"
                 << s.inverter << "|"
                 << s.commissioningDate << "\n";
        }
        file.close();
        cout << "Installation data saved successfully!\n";
    }
    void loadInstallation(vector<solarInstallation>& installations)
     {
        ifstream file("installation.txt");
        if (!file) {
            cout << "No previous installation data found.\n";
            return;
        }
        installations.clear();
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string temp;
            solarInstallation s;
            getline(ss, temp, '|');
            s.installationID = stoi(temp);
            getline(ss, s.customerName, '|');
            getline(ss, s.location, '|');
            getline(ss, temp, '|');
            s.systemCapacity = stod(temp);
            getline(ss, temp, '|');
            s.panelCount = stoi(temp);
            getline(ss, s.inverter, '|');
            getline(ss, s.commissioningDate);
            installations.push_back(s);
        }
        file.close();
        cout << "Installation data loaded successfully!\n";
    }

    void saveGeneration( vector<generation>& records)
    {
        ofstream file("generation.txt");
        if (!file) {
            cout << "Unable to open generation file!\n";
            return;
        }
        for (auto& g : records) {
            file << g.recordID << "|"
                 << g.installationID << "|"
                 << g.date << "|"
                 << g.unitsGenerated << "|"
                 << g.peakPower << "\n";
        }
        file.close();
        cout << "Generation data saved successfully!\n";
    }
    void loadGeneration(vector<generation>& records) {
        ifstream file("generation.txt");

        if (!file) {
            cout << "No previous generation data found.\n";
            return;
        }
        records.clear();
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string temp;
            generation g;
            getline(ss, temp, '|');
            g.recordID = stoi(temp);
            getline(ss, temp, '|');
            g.installationID = stoi(temp);
            getline(ss, g.date, '|');
            getline(ss, temp, '|');
            g.unitsGenerated = stod(temp);
            getline(ss, temp);
            g.peakPower = stod(temp);
            records.push_back(g);
        }
         file.close();
        cout << "Generation data loaded successfully!\n";
    }
    void saveBattery(vector<battery>& records) {
    ofstream file("battery.txt");
    if (!file) {
        cout << "Unable to open battery file!\n";
        return;
    }
    for (auto& b : records) {
        file << b.recordID << "|"
             << b.installationID << "|"
             << b.date << "|"
             << b.batteryID << "|"
             << b.capacity << "|"
             << b.currentCharge << "|"
             << b.status << "\n";
    }
    file.close();
    cout << "Battery data saved!\n";
}

void loadBattery(vector<battery>& records) {
    ifstream file("battery.txt");
    if (!file) {
        cout << "No previous battery data found.\n";
        return;
    }
    records.clear();
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string temp;
        battery b;
        getline(ss, temp, '|');
        b.recordID = stoi(temp);
        getline(ss, temp, '|');
        b.installationID = stoi(temp);
        getline(ss, b.date, '|');
        getline(ss, temp, '|');
        b.batteryID = stoi(temp);
        getline(ss, temp, '|');
        b.capacity = stod(temp);
        getline(ss, temp, '|');
        b.currentCharge = stod(temp);
        getline(ss, b.status);
        records.push_back(b);
    }
    file.close();
    cout << "Battery data loaded!\n";
}

void saveConsumption(vector<consumption>& records) {
    ofstream file("consumption.txt");
    if (!file) {
        cout << "Unable to open consumption file!\n";
        return;
    }
    for (auto& c : records) {
        file << c.recordID << "|"
             << c.installationID << "|"
             << c.date << "|"
             << c.loadName << "|"
             << c.unitsConsumed << "\n";
    }
    file.close();
    cout << "Consumption data saved!\n";
}
void loadConsumption(vector<consumption>& records) {
    ifstream file("consumption.txt");
    if (!file) {
        cout << "No previous consumption data found.\n";
        return;
    }
    records.clear();
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string temp;
        consumption c;
        getline(ss, temp, '|');
        c.recordID = stoi(temp);
        getline(ss, temp, '|');
        c.installationID = stoi(temp);
        getline(ss, c.date, '|');
        getline(ss, c.loadName, '|');
        getline(ss, temp);
        c.unitsConsumed = stod(temp);
        records.push_back(c);
    }
    file.close();
    cout << "Consumption data loaded!\n";
}

void saveGridExchange(vector<gridExchange>& records) {
    ofstream file("gridExchange.txt");
    if (!file) {
        cout << "Unable to open grid exchange file!\n";
        return;
    }
    for (auto& g : records) {
        file << g.recordID << "|"
             << g.installationID << "|"
             << g.date << "|"
             << g.importedUnits << "|"
             << g.exportedUnits << "|"
             << g.importTariff << "|"
             << g.exportTariff << "\n";
    }
    file.close();
    cout << "Grid exchange data saved!\n";
}
    void loadGridExchange(vector<gridExchange>& records) {
        ifstream file("gridExchange.txt");
        if (!file) {
            cout << "No previous grid exchange data found.\n";
        return;
        }
     records.clear();
     string line;
     while (getline(file, line)) {
        stringstream ss(line);
        string temp;
        gridExchange g;
        getline(ss, temp, '|');
        g.recordID = stoi(temp);
        getline(ss, temp, '|');
        g.installationID = stoi(temp);
        getline(ss, g.date, '|');
        getline(ss, temp, '|');
        g.importedUnits = stod(temp);
        getline(ss, temp, '|');
        g.exportedUnits = stod(temp);
        getline(ss, temp, '|');
        g.importTariff = stod(temp);
        getline(ss, temp);
        g.exportTariff = stod(temp);
        records.push_back(g);
    }
    file.close();
    cout << "Grid exchange data loaded!\n";
}

       
};

class solarManagement   {
    vector<solarInstallation> installations;
    vector<generation> generationRecords;
    vector<consumption> consumptionRecords;
    vector<battery> batteryRecords;
    vector<gridExchange> gridExchangeRecords;

    public:
        void addInstallation(){
            solarInstallation s;
            s.addInstallation();
            installations.push_back(s);
            cout<<"Installation added successfully!"<<endl;
        }
        void displayInstallations(){
            if(installations.empty()){
                cout<<"No installations found."<<endl;
                return;
            }
            for(int i=0;i<installations.size();i++){
                cout<<"Installation "<<i+1<<":"<<endl;
                installations[i].displayInstallation();
                cout<<"------------------------"<<endl;
            }
        }
        void addGenerationRecord(){
            generation g;
            g.addGenerationRecord();
            generationRecords.push_back(g);
            cout<<"Generation record added successfully!"<<endl;
        }
        void displayGenerationRecords(){
            if(generationRecords.empty()){
                cout<<"No generation records found."<<endl;
                return;
            }
            for(int i=0;i<generationRecords.size();i++){
                cout<<"Generation Record "<<i+1<<":"<<endl;
                generationRecords[i].displayGeneration();
                cout<<"------------------------"<<endl;
            }
        }
       fileManagement fm;

void saveData() {
    fm.saveInstallation(installations);
    fm.saveGeneration(generationRecords);
    fm.saveBattery(batteryRecords);
    fm.saveConsumption(consumptionRecords);
    fm.saveGridExchange(gridExchangeRecords);
}

void loadData() {
    fm.loadInstallation(installations);
    fm.loadGeneration(generationRecords);
    fm.loadBattery(batteryRecords);
    fm.loadConsumption(consumptionRecords);
    fm.loadGridExchange(gridExchangeRecords);
}
};

int main(){
    int option;
    solarManagement manager;
    manager.loadData();
    do{
    cout<<"========================================\nSOLAR ENERGY MANAGEMENT SYSTEM\n========================================"<<endl;
    cout<<"1. Add Solar Installation"<<endl;   
    cout<<"2. Display Solar Installations"<<endl;
    cout<<"3. Add Generation Record"<<endl;
    cout<<"4. Display Generation Records"<<endl;
    cout<<"5. Add Battery Record"<<endl;
    cout<<"6. Display Battery Records"<<endl;
    cout<<"7. Add Consumption Record"<<endl;
    cout<<"8. Display Consumption Records"<<endl;
    cout<<"9. Add Grid Exchange Record"<<endl;
    cout<<"10. Display Grid Exchange Records"<<endl;
    cout<<"11. Exit"<<endl;
    cout<<"\nEnter your choice: ";
    cin>>option;
    switch (option) {

    case 1: {
    manager.addInstallation();
    break;
}

    case 2: {
        manager.displayInstallations();
        break;
    }

    case 3: {
        manager.addGenerationRecord();
        break;
    }

    case 4: {
        manager.displayGenerationRecords();
        break;
    }

    case 5: {
    manager.saveData();
    cout << "Exiting the program...\n";
    break;
}

    default:
        cout << "Invalid option. Please try again." << endl;
}
}while(option!=5);
return 0;
}

