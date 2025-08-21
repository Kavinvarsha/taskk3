#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <sys/stat.h>
using namespace std;
 
struct Sale {
    string date;
    int saleID;
    string itemName;
    int quantity;
    double unitPrice;
};
 
bool fileExists(const string &filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}
 
string normalizeDate(const string &d) {
    string day = d.substr(0, d.find('/'));
    string month = d.substr(d.find('/') + 1, d.find_last_of('/') - d.find('/') - 1);
    string year = d.substr(d.find_last_of('/') + 1);
    if (day.size() == 1) day = "0" + day;
    if (month.size() == 1) month = "0" + month;
    return year + "-" + month + "-" + day;
}
 
vector<Sale> readCSV(const string &filename) {
    vector<Sale> sales;
    ifstream fin(filename);
    string line;
    getline(fin, line);
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Sale s; string temp;
        getline(ss, s.date, ',');
        getline(ss, temp, ','); s.saleID = stoi(temp);
        getline(ss, s.itemName, ',');
        getline(ss, temp, ','); s.quantity = stoi(temp);
        getline(ss, temp, ','); s.unitPrice = stod(temp);
        sales.push_back(s);
    }
    fin.close();
    return sales;
}
 
void writeCSV(const string &filename, const vector<Sale> &sales) {
    ofstream fout(filename);
    fout << "Date,SaleID,ItemName,Quantity,UnitPrice\n";
    for (auto &s : sales) {
        fout << s.date << ","
             << s.saleID << ","
             << s.itemName << ","
             << s.quantity << ","
             << s.unitPrice << "\n";
    }
    fout.close();
}
 
void writeReport(const string &filename, const vector<Sale> &sales, const string &reportDate) {
    ofstream fout(filename);
    fout << "Date of Report: " << reportDate << "\n\n";
    fout << "Sales Report : Stationary Items Sold\n";
    fout << string(100, '-') << "\n";
    fout << left << setw(15) << "Date"
         << setw(12) << "SaleID"
         << setw(15) << "ItemName"
         << setw(10) << "Quantity"
         << setw(10) << "Price"
         << setw(15) << "SalesAmount" << "\n";
    fout << string(100, '-') << "\n";
 
    string currentDate = "";
    double dailyTotal = 0, grandTotal = 0;
 
    for (size_t i = 0; i < sales.size(); i++) {
        Sale s = sales[i];
        string normDate = normalizeDate(s.date);
        double salesAmount = s.quantity * s.unitPrice;
 
        if (currentDate != "" && currentDate != normDate) {
            fout << string(100, '-') << "\n";
            fout << "Subtotal for " << currentDate << " is : " << dailyTotal << "\n";
            fout << string(100, '-') << "\n";
            dailyTotal = 0;
        }
 
        fout << left << setw(15) << normDate
             << setw(12) << s.saleID
             << setw(15) << s.itemName
             << setw(10) << s.quantity
             << setw(10) << s.unitPrice
             << setw(15) << salesAmount << "\n";
 
        dailyTotal += salesAmount;
        grandTotal += salesAmount;
        currentDate = normDate;
    }
 
    if (!currentDate.empty()) {
        fout << string(100, '-') << "\n";
        fout << "Subtotal for " << currentDate << " is : " << dailyTotal << "\n";
        fout << string(100, '-') << "\n";
    }
 
    fout << "Grand Total: " << grandTotal << "\n";
    fout << string(100, '-') << "\n";
    fout.close();
}
 
void createCSV(const string &filename) {
    int lastID = 0;
    if (fileExists(filename)) {
        vector<Sale> oldSales = readCSV(filename);
        if (!oldSales.empty()) lastID = oldSales.back().saleID;
 
        char choice;
        cout << "File " << filename << " already exists.\n";
        cout << "Do you want to update it? (y/n): ";
        cin >> choice;
        if (choice != 'y' && choice != 'Y') {
            cout << "No update made. Using existing file.\n";
            return;
        }
    } else {
        ofstream fout(filename);
        fout << "Date,SaleID,ItemName,Quantity,UnitPrice\n";
        fout.close();
    }
 
    ofstream fout(filename, ios::app);
    int n;
    cout << "Enter number of records: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        Sale s;
        cout << "Enter Date (d/m/yyyy): ";
        cin >> s.date;
        s.saleID = ++lastID;
        cout << "Enter ItemName: ";
        cin >> s.itemName;
        cout << "Enter Quantity: ";
        cin >> s.quantity;
        cout << "Enter UnitPrice: ";
        cin >> s.unitPrice;
        fout << s.date << "," << s.saleID << "," << s.itemName << ","
             << s.quantity << "," << s.unitPrice << "\n";
    }
    fout.close();
}
 
int main() {
    string inputFile = "sales.csv";
    string tempFile = "temp.csv";
    string reportFile = "report.txt";
 
    createCSV(inputFile);
 
    vector<Sale> sales = readCSV(inputFile);
 
    sort(sales.begin(), sales.end(), [](Sale &a, Sale &b) {
        string da = normalizeDate(a.date);
        string db = normalizeDate(b.date);
        if (da == db) return a.saleID < b.saleID;
        return da < db;
    });
 
    writeCSV(tempFile, sales);
 
    time_t now = time(0);
    tm *ltm = localtime(&now);
    string reportDate = (to_string(1900 + ltm->tm_year) + "-" +
                         (ltm->tm_mon+1 < 10 ? "0" : "") + to_string(ltm->tm_mon+1) + "-" +
                         (ltm->tm_mday < 10 ? "0" : "") + to_string(ltm->tm_mday));
 
    writeReport(reportFile, sales, reportDate);
 
    cout << "Processing complete.\n";
    cout << "Temp file: " << tempFile << "\n";
    cout << "Report file: " << reportFile << "\n";
    cout << "Report generated on: " << reportDate << endl;
 
    return 0;
}
 
 