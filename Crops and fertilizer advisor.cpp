#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <windows.h>
using namespace std;
const int maxCrops = 30, maxProducts = 50, maxUsers = 50;
string cropName[maxCrops], prodName[maxProducts], prodCompany[maxProducts], userName[maxUsers], userPhone[maxUsers], adminPassword = "admin123";
double ureaPerAcre[maxCrops], dapPerAcre[maxCrops], potashPerAcre[maxCrops], prodPrice[maxProducts], bagSize = 50.0;
int cropId[maxCrops], ureaSplits[maxCrops], prodId[maxProducts], prodType[maxProducts], shownList[maxProducts];
int cropCount = 0, prodCount = 0, userCount = 0;
char cropSeason[maxCrops];
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void drawLine(int length) {
    setColor(8);
    cout << "  ";
    for (int i = 0; i < length; i++) {
        cout << "-";
    }
    cout << endl;
    setColor(15);
}
void boxLine(string text) {
    int length = text.length();
    int space = (48 - length) / 2;
    cout << "  |";
    for (int i = 0; i < space; i++) {
        cout << " ";
    }
    cout << text;
    for (int i = 0; i < 48 - space - length; i++) {
        cout << " ";
    }
    cout << "|" << endl;
}
void banner() {
    setColor(11);
    cout << "  +================================================+" << endl;
    cout << "  |                                                |";
    cout << endl;
    setColor(11);
    boxLine("SMART CROP & FERTILIZER ADVISOR");
    boxLine("Grow better. Fertilize smarter.");
    setColor(11);
    cout << "  |                                                |";
    cout << endl;
    cout << "  +================================================+" << endl;
    setColor(15);
}
void newScreen() {
    system("cls");
    banner();
}
void waitKey() {
    setColor(8);
    cout << endl << "  Press Enter to continue...";
    setColor(15);
    cin.ignore(1000, '\n');
    cin.get();
}
void showError(string text) {
    setColor(12);
    cout << text << endl;
    setColor(15);
}
void showSuccess(string text) {
    setColor(10);
    cout << text << endl;
    setColor(15);
}
void showInfo(string text) {
    setColor(11);
    cout << text << endl;
    setColor(15);
}
void menuItem(int number, string text) {
    setColor(11);
    cout << "  |";
    setColor(14);
    cout << "  [" << number << "]  ";
    setColor(15);
    cout << left << setw(41) << text << right;
    setColor(11);
    cout << "|" << endl;
    setColor(15);
}
void title(string text) {
    setColor(11);
    cout << endl << "  +------------------------------------------------+" << endl;
    boxLine(text);
    cout << "  +------------------------------------------------+" << endl;
    setColor(15);
}
int readInt(string prompt, int low, int high) {
    int n;
    while (true) {
        setColor(14);
        cout << prompt;
        setColor(15);
        cin >> n;
        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(1000, '\n');
            showError("  Invalid input! Please enter a whole number.");
        }
        else if (n < low || n > high) {
            setColor(12);
            cout << "  Please enter a number between " << low << " and " << high << "." << endl;
            setColor(15);
        }
        else
            return n;
    }
}
double readAmount(string prompt, bool allowZero) {
    double v;
    while (true) {
        setColor(14);
        cout << prompt;
        setColor(15);
        cin >> v;
        if (cin.fail() || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(1000, '\n');
            showError("  Invalid input! Please enter again.");
        }
        else if (v < 0)
            showError("  Invalid input! Please enter a positive number.");
        else if (v == 0 && allowZero == false)
            showError("  Value must be greater than zero.");
        else
            return v;
    }
}
string readWord(string prompt) {
    string s;
    setColor(14);
    cout << prompt;
    setColor(15);
    cin >> s;
    return s;
}
string readLine(string prompt) {
    string s;
    setColor(14);
    cout << prompt;
    setColor(15);
    getline(cin, s);
    while (s.length() == 0)
        getline(cin, s);
    return s;
}
string toLowerText(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + 32;
    }
    return s;
}
bool containsText(string text, string part) {
    text = toLowerText(text);
    part = toLowerText(part);
    int t = text.length();
    int p = part.length();
    if (p == 0 || p > t)
        return false;
    for (int i = 0; i <= t - p; i++) {
        bool match = true;
        for (int j = 0; j < p; j++) {
            if (text[i + j] != part[j]) {
                match = false;
                break;
            }
        }
        if (match)
            return true;
    }
    return false;
}
bool validPhone(string phone) {
    if (phone.length() != 11)
        return false;
    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9')
            return false;
    }
    return true;
}
int findCrop(int id) {
    for (int i = 0; i < cropCount; i++)
        if (cropId[i] == id)
            return i;
    return -1;
}
int findProduct(int id) {
    for (int i = 0; i < prodCount; i++)
        if (prodId[i] == id)
            return i;
    return -1;
}
string typeName(int type) {
    if (type == 1)
        return "Urea";
    else if (type == 2)
        return "DAP";
    else if (type == 3)
        return "Potash";
    return "Unknown";
}
string seasonName(char s) {
    if (s == 'R') return "Rabi";
    if (s == 'K') return "Kharif";
    return "Both";
}
double toAcres(double area, int unit) {
    if (unit == 1)
        return area;
    else if (unit == 2)
        return area / 8.0;
    else if (unit == 3)
        return area / 160.0;
    else if (unit == 4)
        return area * 2.47105;
    else if (unit == 5)
        return area / 4046.86;
    return 0;
}
bool fileExists(string name) {
    ifstream f(name.c_str());
    if (f) {
        f.close();
        return true;
    }
    return false;
}
void saveCrops() {
    ofstream f("crops.txt");
    for (int i = 0; i < cropCount; i++) {
        f << cropId[i] << " " << cropName[i] << " " << cropSeason[i] << " "
            << ureaPerAcre[i] << " " << dapPerAcre[i] << " "
            << potashPerAcre[i] << " " << ureaSplits[i] << endl;
    }
    f.close();
}
void saveProducts() {
    ofstream f("products.txt");
    for (int i = 0; i < prodCount; i++) {
        f << prodId[i] << " " << prodName[i] << " " << prodCompany[i] << " "
            << prodType[i] << " " << prodPrice[i] << endl;
    }
    f.close();
}
void saveUsers() {
    ofstream f("users.txt");
    for (int i = 0; i < userCount; i++)
        f << userName[i] << endl << userPhone[i] << endl;
    f.close();
}
void loadCrops() {
    cropCount = 0;
    ifstream f("crops.txt");
    while (cropCount < maxCrops &&
        f >> cropId[cropCount] >> cropName[cropCount] >> cropSeason[cropCount]
        >> ureaPerAcre[cropCount] >> dapPerAcre[cropCount]
        >> potashPerAcre[cropCount] >> ureaSplits[cropCount]) {
        cropCount++;
    }
    f.close();
}
void loadProducts() {
    prodCount = 0;
    ifstream f("products.txt");
    while (prodCount < maxProducts &&
        f >> prodId[prodCount] >> prodName[prodCount] >> prodCompany[prodCount]
        >> prodType[prodCount] >> prodPrice[prodCount]) {
        prodCount++;
    }
    f.close();
}
void loadUsers() {
    userCount = 0;
    ifstream f("users.txt");
    while (userCount < maxUsers && getline(f, userName[userCount]) && getline(f, userPhone[userCount]))
        userCount++;
    f.close();
}
void addCropData(int id, string name, char season, double u, double d, double p, int splits) {
    cropId[cropCount] = id;
    cropName[cropCount] = name;
    cropSeason[cropCount] = season;
    ureaPerAcre[cropCount] = u;
    dapPerAcre[cropCount] = d;
    potashPerAcre[cropCount] = p;
    ureaSplits[cropCount] = splits;
    cropCount++;
}
void addProductData(int id, string name, string company, int type, double price) {
    prodId[prodCount] = id;
    prodName[prodCount] = name;
    prodCompany[prodCount] = company;
    prodType[prodCount] = type;
    prodPrice[prodCount] = price;
    prodCount++;
}
void createDefaultCrops() {
    cropCount = 0;
    addCropData(1, "Wheat", 'R', 100, 50, 25, 2);
    addCropData(2, "Rice", 'K', 100, 50, 50, 3);
    addCropData(3, "Cotton", 'K', 150, 75, 50, 3);
    addCropData(4, "Sugarcane", 'B', 200, 100, 50, 3);
    addCropData(5, "Maize", 'B', 150, 100, 50, 2);
    saveCrops();
}
void createDefaultProducts() {
    prodCount = 0;
    addProductData(101, "SonaUrea", "FFC", 1, 4400);
    addProductData(102, "EngroUrea", "Engro", 1, 4500);
    addProductData(103, "FatimaUrea", "Fatima", 1, 4350);
    addProductData(201, "ZarkhezDAP", "Engro", 2, 11800);
    addProductData(202, "FFCDAP", "FFC", 2, 11500);
    addProductData(301, "SOPPotash", "Fatima", 3, 8000);
    addProductData(302, "MOPPotash", "Engro", 3, 7200);
    saveProducts();
}
void loadAll() {
    if (fileExists("crops.txt"))
        loadCrops();
    else
        createDefaultCrops();
    if (fileExists("products.txt"))
        loadProducts();
    else
        createDefaultProducts();
    loadUsers();
}
void registerUser() {
    newScreen();
    title("REGISTER NEW USER");
    if (userCount >= maxUsers) {
        showError("  Sorry, user limit reached.");
        return;
    }
    string name = readLine("  Enter your full name: ");
    string phone = readWord("  Enter phone number (11 digits): ");
    if (validPhone(phone) == false) {
        showError("  Invalid phone number! It must be 11 digits.");
        return;
    }
    for (int i = 0; i < userCount; i++) {
        if (userName[i] == name && userPhone[i] == phone) {
            showError("  This user is already registered. Please login.");
            return;
        }
    }
    userName[userCount] = name;
    userPhone[userCount] = phone;
    userCount++;
    saveUsers();
    showSuccess("  Registration successful! You can now login.");
}
int loginUser() {
    newScreen();
    title("USER LOGIN");
    for (int attempt = 1; attempt <= 3; attempt++) {
        string name = readLine("  Name  : ");
        string phone = readWord("  Phone : ");
        for (int i = 0; i < userCount; i++) {
            if (userName[i] == name && userPhone[i] == phone) {
                setColor(10);
                cout << "  Welcome, " << name << "!" << endl;
                setColor(15);
                return i;
            }
        }
        setColor(12);
        cout << "  Wrong name or phone. Attempts left: " << 3 - attempt << endl;
        setColor(15);
    }
    showError("  Too many wrong attempts. Returning to main menu.");
    return -1;
}
bool adminLogin() {
    newScreen();
    title("ADMIN LOGIN");
    for (int attempt = 1; attempt <= 3; attempt++) {
        string pass = readWord("  Enter admin password: ");
        if (pass == adminPassword)
            return true;
        setColor(12);
        cout << "  Wrong password. Attempts left: " << 3 - attempt << endl;
        setColor(15);
    }
    return false;
}
void showCrops() {
    cout << endl;
    setColor(14);
    cout << "  " << left << setw(5) << "ID" << setw(14) << "Crop" << setw(9) << "Season"
        << setw(10) << "Urea/acre" << setw(9) << "DAP/acre" << setw(12) << "Potash/acre" << endl;
    setColor(15);
    drawLine(62);
    for (int i = 0; i < cropCount; i++) {
        cout << "  " << left << setw(5) << cropId[i] << setw(14) << cropName[i]
            << setw(9) << seasonName(cropSeason[i]) << setw(10) << ureaPerAcre[i]
            << setw(9) << dapPerAcre[i] << setw(12) << potashPerAcre[i] << endl;
    }
    drawLine(62);
    cout << "  (amounts are in kg)" << endl;
}
void printShownProducts(int n) {
    cout << endl;
    setColor(14);
    cout << "  " << left << setw(6) << "ID" << setw(16) << "Product" << setw(10) << "Company"
        << setw(8) << "Type" << setw(10) << "Price/bag" << endl;
    setColor(15);
    drawLine(54);
    for (int k = 0; k < n; k++) {
        int i = shownList[k];
        cout << "  " << left << setw(6) << prodId[i] << setw(16) << prodName[i]
            << setw(10) << prodCompany[i] << setw(8) << typeName(prodType[i])
            << setw(10) << fixed << setprecision(0) << prodPrice[i] << endl;
    }
    drawLine(54);
}
int buildSortedList(int type, int sortMode) {
    int n = 0;
    for (int i = 0; i < prodCount; i++) {
        if (type == 0 || prodType[i] == type) {
            shownList[n] = i;
            n++;
        }
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int a = shownList[j];
            int b = shownList[j + 1];
            bool needSwap;
            if (sortMode == 1)
                needSwap = prodPrice[a] > prodPrice[b];
            else
                needSwap = prodName[a] > prodName[b];
            if (needSwap) {
                int temp = shownList[j];
                shownList[j] = shownList[j + 1];
                shownList[j + 1] = temp;
            }
        }
    }
    return n;
}
void showAllProducts() {
    cout << endl << "  Sort by: 1) Price  2) Name" << endl;
    int mode = readInt("  Your choice: ", 1, 2);
    int n = buildSortedList(0, mode);
    printShownProducts(n);
}
void searchRecords() {
    newScreen();
    title("SEARCH CROPS AND FERTILIZERS");
    string word = readWord("  Enter name (or part of name) to search: ");
    bool found = false;
    cout << endl << "  --- Crops ---" << endl;
    for (int i = 0; i < cropCount; i++) {
        if (containsText(cropName[i], word)) {
            cout << "  ID " << cropId[i] << " : " << cropName[i]
                << " (" << seasonName(cropSeason[i]) << " season)" << endl;
            found = true;
        }
    }
    cout << endl << "  --- Fertilizer products ---" << endl;
    for (int i = 0; i < prodCount; i++) {
        if (containsText(prodName[i], word) || containsText(prodCompany[i], word)
            || containsText(typeName(prodType[i]), word)) {
            cout << "  ID " << prodId[i] << " : " << prodName[i] << " | "
                << prodCompany[i] << " | " << typeName(prodType[i])
                << " | Rs " << fixed << setprecision(0) << prodPrice[i] << " per bag" << endl;
            found = true;
        }
    }
    if (found == false) {
        setColor(12);
        cout << "  No record found for \"" << word << "\"." << endl;
        setColor(15);
    }
}
int chooseProduct(int type, int sortMode) {
    int n = buildSortedList(type, sortMode);
    if (n == 0) {
        cout << "  No " << typeName(type) << " products stored." << endl;
        return -1;
    }
    cout << endl << "  Available " << typeName(type) << " products:";
    printShownProducts(n);
    while (true) {
        int id = readInt("  Enter product ID to select: ", 1, 99999);
        int index = findProduct(id);
        if (index != -1 && prodType[index] == type)
            return index;
        showError("  Please choose an ID from the list above.");
    }
}
int bagsNeeded(double kg) {
    int bags = (int)(kg / bagSize);
    if (kg > bags * bagSize)
        bags++;
    return bags;
}
void saveHistory(string user, string phone, string date, double acres, string crop,
    double urea, double dap, double potash, double cost) {
    ofstream f("history.txt", ios::app);
    f << fixed << setprecision(2);
    f << user << endl << phone << " " << date << " " << acres << " " << crop << " "
        << urea << " " << dap << " " << potash << " " << cost << endl;
    f.close();
}
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
bool validDate(string d) {
    if (d.length() != 10 || d[2] != '-' || d[5] != '-')
        return false;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && (d[i] < '0' || d[i] > '9'))
            return false;
    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[3] - '0') * 10 + (d[4] - '0');
    int year = (d[6] - '0') * 1000 + (d[7] - '0') * 100 + (d[8] - '0') * 10 + (d[9] - '0');
    if (month < 1 || month > 12 || year < 2000 || year > 2100 || day < 1)
        return false;
    int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;
    return day <= maxDay;
}
void newRecommendation(string user, string phone) {
    newScreen();
    title("NEW FERTILIZER RECOMMENDATION");
    double area = readAmount("  Enter land area (number): ", false);
    cout << endl << "  Select unit:" << endl;
    cout << "  1) Acre" << endl << "  2) Kanal" << endl << "  3) Marla" << endl << "  4) Hectare" << endl << "  5) Square meters" << endl;
    int unit = readInt("  Your choice: ", 1, 5);
    double acres = toAcres(area, unit);
    if (acres > 100000) {
        showError("  Area is too large. Maximum allowed is 100000 acres.");
        return;
    }
    cout << fixed << setprecision(3);
    cout << endl << "  Your land = " << acres << " acre (standard unit)" << endl;
    if (cropCount == 0) {
        showError("  No crops stored. Ask the admin to add crops.");
        return;
    }
    cout << endl << "  Supported crops:";
    showCrops();
    int c;
    while (true) {
        int id = readInt("  Enter crop ID: ", 1, 99999);
        c = findCrop(id);
        if (c != -1)
            break;
        showError("  Unknown crop ID. Try again.");
    }
    cout << endl << "  Growing season: 1) Rabi  2) Kharif" << endl;
    int s = readInt("  Your choice: ", 1, 2);
    char season;
    if (s == 1)
        season = 'R';
    else
        season = 'K';
    if (cropSeason[c] != 'B' && cropSeason[c] != season) {
        cout << endl << "  WARNING: " << cropName[c] << " is normally grown in "
            << seasonName(cropSeason[c]) << " season, not " << seasonName(season) << "." << endl;
        int go = readInt("  Continue anyway? (1 = Yes, 0 = No): ", 0, 1);
        if (go == 0)
            return;
    }
    cout << endl << "  Soil type (optional): 0) Skip  1) Sandy  2) Loamy  3) Clay" << endl;
    int soil = readInt("  Your choice: ", 0, 3);
    double factor = 1.0;
    if (soil == 1)
        factor = 1.10;
    else if (soil == 3)
        factor = 0.95;
    else
        factor = 1.0;
    double urea = ureaPerAcre[c] * acres * factor;
    double dap = dapPerAcre[c] * acres * factor;
    double potash = potashPerAcre[c] * acres * factor;
    title("RECOMMENDED FERTILIZER QUANTITY");
    cout << fixed << setprecision(2);
    cout << "  Crop : " << cropName[c] << "     Land : " << acres << " acre" << endl << endl;
    setColor(14);
    cout << "  " << left << setw(12) << "Fertilizer" << setw(14) << "Quantity (kg)" << "Bags (50 kg)" << endl;
    setColor(15);
    drawLine(39);
    cout << "  " << left << setw(12) << "Urea" << setw(14) << urea << bagsNeeded(urea) << endl;
    cout << "  " << left << setw(12) << "DAP" << setw(14) << dap << bagsNeeded(dap) << endl;
    cout << "  " << left << setw(12) << "Potash" << setw(14) << potash << bagsNeeded(potash) << endl;
    drawLine(39);
    cout << endl << "  How do you want products sorted?  1) By price  2) By name" << endl;
    int sortMode = readInt("  Your choice: ", 1, 2);
    double totalCost = 0;
    double kgList[3] = { urea, dap, potash };
    for (int type = 1; type <= 3; type++) {
        double kg = kgList[type - 1];
        if (kg <= 0)
            continue;
        int p = chooseProduct(type, sortMode);
        if (p != -1) {
            double cost = bagsNeeded(kg) * prodPrice[p];
            totalCost = totalCost + cost;
            cout << "  Selected: " << prodName[p] << " (" << prodCompany[p] << ")  "
                << bagsNeeded(kg) << " bags x Rs " << setprecision(0) << prodPrice[p]
                << " = Rs " << cost << endl << setprecision(2);
        }
    }
    title("ESTIMATED COST");
    setColor(10);
    cout << "  Total estimated fertilizer cost: Rs " << setprecision(0) << totalCost << endl;
    setColor(15);
    cout << setprecision(2);
    title("APPLICATION SCHEDULE");
    int splits = ureaSplits[c];
    if (splits < 1)
        splits = 1;
    double dose = urea / splits;
    cout << "  At sowing   : DAP " << dap << " kg + Potash " << potash << " kg";
    cout << " + Urea (dose 1) " << dose << " kg" << endl;
    for (int i = 2; i <= splits; i++) {
        cout << "  After " << (i - 1) * 30 << " days : Urea (dose " << i << ") " << dose << " kg" << endl;
    }
    cout << endl;
    string date = readWord("  Enter today's date (DD-MM-YYYY): ");
    while (validDate(date) == false) {
        showError("  Invalid date! Use DD-MM-YYYY, for example 01-10-2026.");
        date = readWord("  Enter today's date (DD-MM-YYYY): ");
    }
    saveHistory(user, phone, date, acres, cropName[c], urea, dap, potash, totalCost);
    showSuccess("  Record saved in history.");
    showInfo("  Note: this is a guide only, not a replacement for expert advice.");
}
void viewHistory(string user, string phone) {
    newScreen();
    title("YOUR PAST RECOMMENDATIONS");
    ifstream f("history.txt");
    string u, p, date, crop;
    double acres, urea, dap, potash, cost;
    bool found = false;
    while (getline(f, u) && f >> p >> date >> acres >> crop >> urea >> dap >> potash >> cost) {
        f.ignore(1000, '\n');
        if (u == user && p == phone) {
            found = true;
            drawLine(54);
            cout << "  Date: " << date << " | Crop: " << crop << " | Area: "
                << fixed << setprecision(2) << acres << " acre" << endl;
            cout << "     Urea " << urea << " kg, DAP " << dap << " kg, Potash " << potash
                << " kg | Cost: Rs " << setprecision(0) << cost << endl << endl;
        }
    }
    f.close();
    if (found == false)
        showError("  No history found yet.");
}
char readSeason() {
    showInfo("  Season: 1) Rabi  2) Kharif  3) Both");
    int s = readInt("  Your choice: ", 1, 3);
    if (s == 1) return 'R';
    if (s == 2) return 'K';
    return 'B';
}
void addCrop() {
    newScreen();
    title("ADD CROP");
    if (cropCount >= maxCrops) {
        showError("  Crop list is full.");
        return;
    }
    int id = readInt("  Crop ID (number): ", 1, 99999);
    if (findCrop(id) != -1) {
        showError("  Duplicate ID! A crop with this ID already exists.");
        return;
    }
    cropId[cropCount] = id;
    cropName[cropCount] = readWord("  Crop name (one word): ");
    cropSeason[cropCount] = readSeason();
    ureaPerAcre[cropCount] = readAmount("  Urea kg per acre   : ", true);
    dapPerAcre[cropCount] = readAmount("  DAP kg per acre    : ", true);
    potashPerAcre[cropCount] = readAmount("  Potash kg per acre : ", true);
    ureaSplits[cropCount] = readInt("  Number of urea doses (1-5): ", 1, 5);
    cropCount++;
    saveCrops();
    showSuccess("  Crop added successfully.");
}
void updateCrop() {
    newScreen();
    title("UPDATE CROP");
    showCrops();
    int id = readInt("  Enter ID of crop to update: ", 1, 99999);
    int c = findCrop(id);
    if (c == -1) {
        showError("  Crop not found.");
        return;
    }
    cropName[c] = readWord("  New crop name (one word): ");
    cropSeason[c] = readSeason();
    ureaPerAcre[c] = readAmount("  Urea kg per acre   : ", true);
    dapPerAcre[c] = readAmount("  DAP kg per acre    : ", true);
    potashPerAcre[c] = readAmount("  Potash kg per acre : ", true);
    ureaSplits[c] = readInt("  Number of urea doses (1-5): ", 1, 5);
    saveCrops();
    showSuccess("  Crop updated successfully.");
}
void deleteCrop() {
    newScreen();
    title("DELETE CROP");
    showCrops();
    int id = readInt("  Enter ID of crop to delete: ", 1, 99999);
    int c = findCrop(id);
    if (c == -1) {
        showError("  Crop not found.");
        return;
    }
    cout << endl << "  You are about to delete: " << cropName[c] << endl;
    int sure = readInt("  Are you sure? (1 = Yes, 0 = No): ", 0, 1);
    if (sure == 0) {
        showInfo("  Delete cancelled. No changes were made.");
        return;
    }
    for (int i = c; i < cropCount - 1; i++) {
        cropId[i] = cropId[i + 1];
        cropName[i] = cropName[i + 1];
        cropSeason[i] = cropSeason[i + 1];
        ureaPerAcre[i] = ureaPerAcre[i + 1];
        dapPerAcre[i] = dapPerAcre[i + 1];
        potashPerAcre[i] = potashPerAcre[i + 1];
        ureaSplits[i] = ureaSplits[i + 1];
    }
    cropCount--;
    saveCrops();
    showSuccess("  Crop deleted successfully.");
}
void addProduct() {
    newScreen();
    title("ADD FERTILIZER PRODUCT");
    if (prodCount >= maxProducts) {
        showError("  Product list is full.");
        return;
    }
    int id = readInt("  Product ID (number): ", 1, 99999);
    if (findProduct(id) != -1) {
        showError("  Duplicate ID! A product with this ID already exists.");
        return;
    }
    prodId[prodCount] = id;
    prodName[prodCount] = readWord("  Product name (one word): ");
    prodCompany[prodCount] = readWord("  Company name (one word): ");
    showInfo("  Type: 1) Urea  2) DAP  3) Potash");
    prodType[prodCount] = readInt("  Your choice: ", 1, 3);
    prodPrice[prodCount] = readAmount("  Price of one 50 kg bag (Rs): ", false);
    prodCount++;
    saveProducts();
    showSuccess("  Product added successfully.");
}
void updateProduct() {
    newScreen();
    title("UPDATE PRODUCT");
    showAllProducts();
    int id = readInt("  Enter ID of product to update: ", 1, 99999);
    int p = findProduct(id);
    if (p == -1) {
        showError("  Product not found.");
        return;
    }
    prodName[p] = readWord("  New product name (one word): ");
    prodCompany[p] = readWord("  New company name (one word): ");
    showInfo("  Type: 1) Urea  2) DAP  3) Potash");
    prodType[p] = readInt("  Your choice: ", 1, 3);
    prodPrice[p] = readAmount("  New price of one 50 kg bag (Rs): ", false);
    saveProducts();
    showSuccess("  Product updated successfully.");
}
void deleteProduct() {
    newScreen();
    title("DELETE PRODUCT");
    showAllProducts();
    int id = readInt("  Enter ID of product to delete: ", 1, 99999);
    int p = findProduct(id);
    if (p == -1) {
        showError("  Product not found.");
        return;
    }
    cout << endl << "  You are about to delete: " << prodName[p]
        << " (" << prodCompany[p] << ")" << endl;
    int sure = readInt("  Are you sure? (1 = Yes, 0 = No): ", 0, 1);
    if (sure == 0) {
        showInfo("  Delete cancelled. No changes were made.");
        return;
    }
    for (int i = p; i < prodCount - 1; i++) {
        prodId[i] = prodId[i + 1];
        prodName[i] = prodName[i + 1];
        prodCompany[i] = prodCompany[i + 1];
        prodType[i] = prodType[i + 1];
        prodPrice[i] = prodPrice[i + 1];
    }
    prodCount--;
    saveProducts();
    showSuccess("  Product deleted successfully.");
}
void adminMenu() {
    int choice;
    do {
        newScreen();
        title("ADMIN MENU");
        menuItem(1, "View crops");
        menuItem(2, "Add crop");
        menuItem(3, "Update crop");
        menuItem(4, "Delete crop");
        menuItem(5, "View products");
        menuItem(6, "Add product");
        menuItem(7, "Update product");
        menuItem(8, "Delete product");
        menuItem(9, "Back to main menu");
        setColor(11);
        cout << "  +------------------------------------------------+" << endl;
        setColor(15);
        choice = readInt("  Your choice: ", 1, 9);
        if (choice == 1)
            showCrops();
        else if (choice == 2)
            addCrop();
        else if (choice == 3)
            updateCrop();
        else if (choice == 4)
            deleteCrop();
        else if (choice == 5)
            showAllProducts();
        else if (choice == 6)
            addProduct();
        else if (choice == 7)
            updateProduct();
        else if (choice == 8)
            deleteProduct();
        if (choice != 9)
            waitKey();
    } while (choice != 9);
}
void userMenu(string user, string phone) {
    int choice;
    do {
        newScreen();
        title("USER MENU  -  " + user);
        menuItem(1, "New fertilizer recommendation");
        menuItem(2, "View my history");
        menuItem(3, "Search crops / fertilizers");
        menuItem(4, "View all products (sorted)");
        menuItem(5, "Logout");
        setColor(11);
        cout << "  +------------------------------------------------+" << endl;
        setColor(15);
        choice = readInt("  Your choice: ", 1, 5);
        if (choice == 1)
            newRecommendation(user, phone);
        else if (choice == 2)
            viewHistory(user, phone);
        else if (choice == 3)
            searchRecords();
        else if (choice == 4)
            showAllProducts();
        if (choice != 5)
            waitKey();
    } while (choice != 5);
}
int main() {
    SetConsoleTitleA("Smart Crop & Fertilizer Advisor");
    loadAll();
    int choice;
    do {
        newScreen();
        setColor(14);
        cout << "\n  Welcome!Your smart helper for crops and fertilizers. \n";
        setColor(15);
        title("MAIN MENU");
        menuItem(1, "Register");
        menuItem(2, "User login");
        menuItem(3, "Admin login");
        menuItem(4, "Exit");
        setColor(11);
        cout << "  +------------------------------------------------+" << endl;
        setColor(15);
        choice = readInt("  Your choice: ", 1, 4);
        if (choice == 1) {
            registerUser();
            waitKey();
        }
        else if (choice == 2) {
            int u = loginUser();
            if (u != -1) {
                waitKey();
                userMenu(userName[u], userPhone[u]);
            }
            else {
                waitKey();
            }
        }
        else if (choice == 3) {
            if (adminLogin()) {
                adminMenu();
            }
            else {
                showError("  Too many wrong attempts.");
                waitKey();
            }
        }
        else if (choice == 4) {
            newScreen();
            title("GOODBYE!");
            setColor(14);
            cout << "\n  Thank you for using Smart Crop & Fertilizer Advisor. " << endl << "          (:     Happy Farming!!!     :)\n";
            setColor(15);
        }
    } while (choice != 4);
    setColor(7);
    return 0;
}