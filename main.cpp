#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <cctype>
#include <ctime>
#include <cstdlib>

using namespace std;

struct Booking {
    int roomNo;
    string name;
    string phone;
    string roomType;
    int ratePerDay;
    int days;
    int foodBill;
    string checkInTime;
};

struct HotelConfig {
    string hotelName;
    string upiId;
};

class Hotel {
private:
    const string DATA_FILE = "bookings.txt";
    const string HISTORY_FILE = "history.txt";
    const string CONFIG_FILE = "config.txt";

    int readInt(const string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val && val >= minVal && val <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return val;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between "
                 << minVal << " and " << maxVal << ".\n";
        }
    }

    string sanitizeField(string text) {
        for (size_t i = 0; i < text.size(); ++i) {
            if (text[i] == '|') text[i] = ' ';
        }
        return text;
    }

    string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    string toLowerStr(string s) {
        for (size_t i = 0; i < s.size(); ++i) {
            s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
        }
        return s;
    }

    string toUpperStr(string s) {
        for (size_t i = 0; i < s.size(); ++i) {
            s[i] = static_cast<char>(toupper(static_cast<unsigned char>(s[i])));
        }
        return s;
    }

    string urlEncode(const string& s) {
        ostringstream out;
        for (size_t i = 0; i < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '@') {
                out << c;
            } else if (c == ' ') {
                out << "%20";
            } else {
                out << '%' << uppercase << hex << setw(2) << setfill('0') << static_cast<int>(c) << nouppercase << dec;
            }
        }
        return out.str();
    }

    string escapeCsv(const string& s) {
        string out = "\"";
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '"') out += "\"\"";
            else out += s[i];
        }
        out += "\"";
        return out;
    }

    string escapeHtml(const string& s) {
        string out;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '&') out += "&amp;";
            else if (s[i] == '<') out += "&lt;";
            else if (s[i] == '>') out += "&gt;";
            else if (s[i] == '"') out += "&quot;";
            else out += s[i];
        }
        return out;
    }

    string currentTimestamp() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char buf[32];
        strftime(buf, sizeof(buf), "%d-%m-%Y %I:%M %p", ltm);
        return string(buf);
    }

    string readNonEmptyString(const string& prompt) {
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);
            input = sanitizeField(trim(input));
            if (!input.empty()) return input;
            cout << "Input cannot be blank. Please try again.\n";
        }
    }

    string readPhone(const string& prompt) {
        while (true) {
            cout << prompt;
            string phone;
            getline(cin, phone);
            phone = trim(phone);

            bool allDigits = (phone.size() == 10);
            for (size_t i = 0; i < phone.size() && allDigits; ++i) {
                if (!isdigit(static_cast<unsigned char>(phone[i]))) {
                    allDigits = false;
                }
            }
            if (allDigits) return phone;
            cout << "Please enter a valid 10-digit mobile number.\n";
        }
    }

    HotelConfig loadConfig() {
        HotelConfig cfg;
        cfg.hotelName = "Grand Stay Hotel";
        cfg.upiId = "grandstay@upi";

        ifstream fin(CONFIG_FILE.c_str());
        if (!fin) return cfg;

        string line;
        if (getline(fin, line) && !line.empty()) {
            stringstream ss(line);
            string hName, upi;
            if (getline(ss, hName, '|') && getline(ss, upi, '|')) {
                if (!trim(hName).empty()) cfg.hotelName = trim(hName);
                if (!trim(upi).empty()) cfg.upiId = trim(upi);
            }
        }
        return cfg;
    }

    void saveConfig(const HotelConfig& cfg) {
        ofstream fout(CONFIG_FILE.c_str());
        fout << sanitizeField(cfg.hotelName) << "|" << sanitizeField(cfg.upiId) << "\n";
    }

    bool getRoomInfo(int roomNo, string& type, int& rate) {
        if (roomNo >= 101 && roomNo <= 105) {
            type = "Standard";
            rate = 1500;
            return true;
        }
        if (roomNo >= 201 && roomNo <= 205) {
            type = "Deluxe";
            rate = 2500;
            return true;
        }
        if (roomNo >= 301 && roomNo <= 305) {
            type = "Suite";
            rate = 4000;
            return true;
        }
        return false;
    }

    vector<Booking> loadBookings() {
        vector<Booking> list;
        ifstream fin(DATA_FILE.c_str());
        if (!fin) return list;

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string rStr, name, phone, type, rateStr, daysStr, foodStr, checkIn;

            if (getline(ss, rStr, '|') &&
                getline(ss, name, '|') &&
                getline(ss, phone, '|') &&
                getline(ss, type, '|') &&
                getline(ss, rateStr, '|') &&
                getline(ss, daysStr, '|') &&
                getline(ss, foodStr, '|')) {
                getline(ss, checkIn, '|');
                try {
                    Booking b;
                    b.roomNo = stoi(rStr);
                    b.name = name;
                    b.phone = phone;
                    b.roomType = type;
                    b.ratePerDay = stoi(rateStr);
                    b.days = stoi(daysStr);
                    b.foodBill = stoi(foodStr);
                    b.checkInTime = checkIn.empty() ? "N/A" : checkIn;
                    list.push_back(b);
                } catch (...) {
                    // Skip corrupted lines safely
                }
            }
        }
        return list;
    }

    void saveBookings(const vector<Booking>& list) {
        ofstream fout(DATA_FILE.c_str());
        for (size_t i = 0; i < list.size(); ++i) {
            const Booking& b = list[i];
            fout << b.roomNo << "|" << b.name << "|" << b.phone << "|"
                 << b.roomType << "|" << b.ratePerDay << "|"
                 << b.days << "|" << b.foodBill << "|" << b.checkInTime << "\n";
        }
    }

    int findBookingIndex(const vector<Booking>& list, int roomNo) {
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].roomNo == roomNo) return static_cast<int>(i);
        }
        return -1;
    }

    void printTierRow(const vector<Booking>& list, const string& label, int startRoom, int endRoom) {
        cout << left << setw(24) << label << ": ";
        for (int r = startRoom; r <= endRoom; ++r) {
            bool booked = (findBookingIndex(list, r) != -1);
            cout << r << (booked ? "[BOOKED]  " : "[FREE]    ");
        }
        cout << "\n";
    }

    string generateHtmlReceipt(
        const Booking& b,
        const HotelConfig& cfg,
        double roomTotal,
        double foodTotal,
        const string& promoCode,
        double discountAmt,
        double gst,
        double grandTotal,
        const string& checkOutTime
    ) {
        ostringstream fileName;
        fileName << "receipt_room_" << b.roomNo << ".html";

        ostringstream amountStream;
        amountStream << fixed << setprecision(2) << grandTotal;
        string amtStr = amountStream.str();

        ostringstream noteStream;
        noteStream << "Room " << b.roomNo << " Hotel Bill";

        string upiUri = "upi://pay?pa=" + urlEncode(cfg.upiId)
                      + "&pn=" + urlEncode(cfg.hotelName)
                      + "&am=" + amtStr
                      + "&cu=INR"
                      + "&tn=" + urlEncode(noteStream.str());

        string qrImgUrl = "https://api.qrserver.com/v1/create-qr-code/?size=200x200&data="
                        + urlEncode(upiUri);

        ofstream out(fileName.str().c_str());
        out << fixed << setprecision(2);
        out << "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n"
            << "<meta charset=\"UTF-8\">\n"
            << "<title>Invoice - Room " << b.roomNo << "</title>\n"
            << "<style>\n"
            << "  body { font-family: Arial, sans-serif; background: #f4f6f8; padding: 30px; color: #222; }\n"
            << "  .invoice { max-width: 620px; margin: 0 auto; background: #fff; padding: 28px; border-radius: 10px; box-shadow: 0 4px 16px rgba(0,0,0,0.08); }\n"
            << "  .top { display: flex; justify-content: space-between; align-items: center; border-bottom: 2px solid #013358; padding-bottom: 12px; margin-bottom: 18px; }\n"
            << "  h1 { margin: 0; color: #013358; font-size: 24px; }\n"
            << "  .meta { font-size: 13px; color: #555; line-height: 1.6; margin-bottom: 18px; }\n"
            << "  table { width: 100%; border-collapse: collapse; margin-bottom: 18px; }\n"
            << "  th, td { padding: 10px; border-bottom: 1px solid #e5e7eb; text-align: left; }\n"
            << "  th { background: #013358; color: #fff; }\n"
            << "  .right { text-align: right; }\n"
            << "  .total-row { font-size: 18px; font-weight: bold; background: #f0f9ff; }\n"
            << "  .upi-box { text-align: center; border: 1px dashed #94a3b8; border-radius: 8px; padding: 16px; margin-top: 18px; }\n"
            << "  .print-btn { margin-top: 16px; padding: 10px 20px; background: #013358; color: #fff; border: none; border-radius: 6px; cursor: pointer; font-size: 14px; }\n"
            << "  @media print { .print-btn { display: none; } body { background: #fff; padding: 0; } }\n"
            << "</style>\n</head>\n<body>\n"
            << "<div class=\"invoice\">\n"
            << "  <div class=\"top\">\n"
            << "    <div><h1>" << escapeHtml(cfg.hotelName) << "</h1><small>Tax Invoice &amp; UPI Payment Receipt</small></div>\n"
            << "    <div style=\"text-align:right;\"><strong>Room " << b.roomNo << "</strong><br><small>" << escapeHtml(b.roomType) << "</small></div>\n"
            << "  </div>\n"
            << "  <div class=\"meta\">\n"
            << "    <strong>Guest Name:</strong> " << escapeHtml(b.name) << "<br>\n"
            << "    <strong>Mobile:</strong> " << escapeHtml(b.phone) << "<br>\n"
            << "    <strong>Check-In:</strong> " << escapeHtml(b.checkInTime) << " &nbsp;|&nbsp; <strong>Check-Out:</strong> " << escapeHtml(checkOutTime) << "\n"
            << "  </div>\n"
            << "  <table>\n"
            << "    <thead><tr><th>Description</th><th class=\"right\">Amount (Rs.)</th></tr></thead>\n"
            << "    <tbody>\n"
            << "      <tr><td>Room Charges (" << b.days << " day(s) x Rs. " << b.ratePerDay << ")</td><td class=\"right\">" << roomTotal << "</td></tr>\n"
            << "      <tr><td>Food &amp; Room Service</td><td class=\"right\">" << foodTotal << "</td></tr>\n";

        if (discountAmt > 0) {
            out << "      <tr><td>Promo Discount (" << escapeHtml(promoCode) << ")</td><td class=\"right\">- " << discountAmt << "</td></tr>\n";
        }

        out << "      <tr><td>GST (12%)</td><td class=\"right\">" << gst << "</td></tr>\n"
            << "      <tr class=\"total-row\"><td>GRAND TOTAL</td><td class=\"right\">Rs. " << grandTotal << "</td></tr>\n"
            << "    </tbody>\n  </table>\n"
            << "  <div class=\"upi-box\">\n"
            << "    <div style=\"font-weight:bold; margin-bottom:8px;\">Scan &amp; Pay via UPI (GPay / PhonePe / Paytm)</div>\n"
            << "    <img src=\"" << qrImgUrl << "\" alt=\"UPI QR Code\" width=\"180\" height=\"180\" /><br>\n"
            << "    <div style=\"font-size:13px; color:#555; margin-top:6px;\">UPI ID: <strong>" << escapeHtml(cfg.upiId) << "</strong> | Amount: <strong>Rs. " << grandTotal << "</strong></div>\n"
            << "    <div style=\"margin-top:8px;\"><a href=\"" << escapeHtml(upiUri) << "\">Open UPI Payment Link</a></div>\n"
            << "    <button class=\"print-btn\" onclick=\"window.print()\">Print / Save as PDF</button>\n"
            << "  </div>\n"
            << "</div>\n</body>\n</html>\n";

        out.close();
        return fileName.str();
    }

public:
    void viewAvailability() {
        vector<Booking> list = loadBookings();
        cout << "\n--- Hotel Room Availability ---\n";
        printTierRow(list, "Standard (Rs. 1500/day)", 101, 105);
        printTierRow(list, "Deluxe   (Rs. 2500/day)", 201, 205);
        printTierRow(list, "Suite    (Rs. 4000/day)", 301, 305);
    }

    void bookRoom() {
        vector<Booking> list = loadBookings();
        viewAvailability();

        Booking b;
        cout << "\n--- Book a Room ---\n";
        while (true) {
            b.roomNo = readInt("Enter Room Number (101-105, 201-205, or 301-305): ", 101, 305);
            if (!getRoomInfo(b.roomNo, b.roomType, b.ratePerDay)) {
                cout << "Invalid room! Choose 101-105 (Standard), 201-205 (Deluxe), or 301-305 (Suite).\n";
                continue;
            }
            if (findBookingIndex(list, b.roomNo) != -1) {
                cout << "Sorry! Room " << b.roomNo << " is already booked.\n";
                return;
            }
            break;
        }

        b.name = readNonEmptyString("Customer Full Name: ");
        b.phone = readPhone("10-Digit Mobile Number: ");
        b.days = readInt("Number of Days (1 - 60): ", 1, 60);
        b.foodBill = 0;
        b.checkInTime = currentTimestamp();

        list.push_back(b);
        saveBookings(list);

        cout << "\nRoom " << b.roomNo << " (" << b.roomType
             << " @ Rs. " << b.ratePerDay << "/day) booked for " << b.name
             << " at " << b.checkInTime << "!\n";
    }

    void displayAll() {
        vector<Booking> list = loadBookings();
        cout << "\n--- All Active Room Bookings ---\n";

        if (list.empty()) {
            cout << "No active bookings found.\n";
            return;
        }

        cout << left
             << setw(7) << "Room"
             << setw(20) << "Customer Name"
             << setw(13) << "Phone"
             << setw(10) << "Type"
             << setw(8) << "Rate"
             << setw(6) << "Days"
             << setw(10) << "Food"
             << "Check-In\n";
        cout << string(92, '-') << "\n";

        for (size_t i = 0; i < list.size(); ++i) {
            const Booking& b = list[i];
            cout << left
                 << setw(7) << b.roomNo
                 << setw(20) << b.name.substr(0, 18)
                 << setw(13) << b.phone
                 << setw(10) << b.roomType
                 << setw(8) << b.ratePerDay
                 << setw(6) << b.days
                 << setw(10) << ("Rs." + to_string(b.foodBill))
                 << b.checkInTime << "\n";
        }
    }

    void searchBooking() {
        vector<Booking> list = loadBookings();
        cout << "\n--- Search Guest (Room No / Name / Phone) ---\n";
        cout << "  1. Search by Room Number\n";
        cout << "  2. Search by Guest Name or Phone\n";
        int mode = readInt("Choose (1-2): ", 1, 2);

        if (mode == 1) {
            int roomNo = readInt("Enter Room Number (101 - 305): ", 101, 305);
            int idx = findBookingIndex(list, roomNo);
            if (idx == -1) {
                cout << "Room " << roomNo << " is currently vacant.\n";
                return;
            }
            const Booking& b = list[idx];
            int estSubtotal = (b.ratePerDay * b.days) + b.foodBill;
            cout << "\nBooking Found:\n";
            cout << "  Room No   : " << b.roomNo << "\n";
            cout << "  Name      : " << b.name << "\n";
            cout << "  Phone     : " << b.phone << "\n";
            cout << "  Room Type : " << b.roomType << " (Rs. " << b.ratePerDay << "/day)\n";
            cout << "  Check-In  : " << b.checkInTime << "\n";
            cout << "  Stay Days : " << b.days << "\n";
            cout << "  Food Bill : Rs. " << b.foodBill << "\n";
            cout << "  Subtotal  : Rs. " << estSubtotal << " (+ 12% GST at checkout)\n";
            return;
        }

        string query = toLowerStr(readNonEmptyString("Enter partial Name or Phone: "));
        bool foundAny = false;
        for (size_t i = 0; i < list.size(); ++i) {
            const Booking& b = list[i];
            if (toLowerStr(b.name).find(query) != string::npos ||
                b.phone.find(query) != string::npos) {
                foundAny = true;
                cout << "  -> Room " << b.roomNo << " (" << b.roomType << ") | "
                     << b.name << " | " << b.phone << " | Days: " << b.days
                     << " | Food: Rs. " << b.foodBill << "\n";
            }
        }
        if (!foundAny) {
            cout << "No matching guest found for '" << query << "'.\n";
        }
    }

    void orderFood() {
        vector<Booking> list = loadBookings();
        cout << "\n--- Room Service / Food Order ---\n";
        int roomNo = readInt("Enter Occupied Room Number (101 - 305): ", 101, 305);

        int idx = findBookingIndex(list, roomNo);
        if (idx == -1) {
            cout << "Room " << roomNo << " is vacant! Book the room first.\n";
            return;
        }

        cout << "Menu for Room " << roomNo << " (" << list[idx].name << "):\n";
        cout << "  1. Breakfast Combo     - Rs. 250\n";
        cout << "  2. Veg Thali / Lunch   - Rs. 400\n";
        cout << "  3. Special Dinner      - Rs. 550\n";
        cout << "  4. Tea/Coffee & Snacks - Rs. 150\n";

        int item = readInt("Select Item (1-4): ", 1, 4);
        int qty = readInt("Quantity (1-20): ", 1, 20);

        int price = 0;
        if (item == 1) price = 250;
        else if (item == 2) price = 400;
        else if (item == 3) price = 550;
        else price = 150;

        int orderTotal = price * qty;
        list[idx].foodBill += orderTotal;
        saveBookings(list);

        cout << "Added Rs. " << orderTotal << " to Room " << roomNo
             << ". Total Food Bill: Rs. " << list[idx].foodBill << "\n";
    }

    void updateBooking() {
        vector<Booking> list = loadBookings();
        cout << "\n--- Update Booking Details ---\n";
        int roomNo = readInt("Enter Room Number to update (101 - 305): ", 101, 305);

        int idx = findBookingIndex(list, roomNo);
        if (idx == -1) {
            cout << "No booking found for Room " << roomNo << ".\n";
            return;
        }

        Booking& b = list[idx];
        cout << "Updating Room " << b.roomNo << " (Current Guest: " << b.name << ")\n";

        cout << "New Customer Name (leave blank to keep '" << b.name << "'): ";
        string newName;
        getline(cin, newName);
        newName = sanitizeField(trim(newName));
        if (!newName.empty()) b.name = newName;

        int changePhone = readInt("Update Phone Number? (1 = Yes, 0 = Keep current): ", 0, 1);
        if (changePhone == 1) {
            b.phone = readPhone("Enter new 10-digit Mobile Number: ");
        }

        b.days = readInt("Updated Number of Days (1 - 60): ", 1, 60);

        saveBookings(list);
        cout << "Booking updated successfully for Room " << b.roomNo << "!\n";
    }

    void checkoutRoom() {
        vector<Booking> list = loadBookings();
        cout << "\n--- Checkout & Generate Bill ---\n";
        int roomNo = readInt("Enter Room Number to checkout (101 - 305): ", 101, 305);

        int idx = findBookingIndex(list, roomNo);
        if (idx == -1) {
            cout << "No active booking found for Room " << roomNo << ".\n";
            return;
        }

        Booking b = list[idx];
        HotelConfig cfg = loadConfig();

        cout << "Promo Code (WELCOME10 = 10% off, VIP20 = 20% off, or press Enter to skip): ";
        string promoInput;
        getline(cin, promoInput);
        string promoCode = toUpperStr(trim(promoInput));

        double roomTotal = static_cast<double>(b.ratePerDay) * b.days;
        double foodTotal = static_cast<double>(b.foodBill);
        double rawSubTotal = roomTotal + foodTotal;

        double discountRate = 0.0;
        if (promoCode == "WELCOME10") discountRate = 0.10;
        else if (promoCode == "VIP20") discountRate = 0.20;
        else if (!promoCode.empty()) {
            cout << "Unknown promo code '" << promoCode << "' (no discount applied).\n";
            promoCode = "";
        }

        double discountAmt = rawSubTotal * discountRate;
        double taxableAmount = rawSubTotal - discountAmt;
        double gst = taxableAmount * 0.12;
        double grandTotal = taxableAmount + gst;
        string checkOutTime = currentTimestamp();

        cout << "\n=====================================\n";
        cout << "   " << cfg.hotelName << " - FINAL BILL\n";
        cout << "=====================================\n";
        cout << "Room No      : " << b.roomNo << " (" << b.roomType << ")\n";
        cout << "Guest Name   : " << b.name << "\n";
        cout << "Phone        : " << b.phone << "\n";
        cout << "Stay         : " << b.days << " day(s) x Rs. " << b.ratePerDay << "\n";
        cout << "-------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Room Charges : Rs. " << roomTotal << "\n";
        cout << "Food Service : Rs. " << foodTotal << "\n";
        if (discountAmt > 0) {
            cout << "Discount     : -Rs. " << discountAmt << " (" << promoCode << ")\n";
        }
        cout << "GST (12%)    : Rs. " << gst << "\n";
        cout << "TOTAL BILL   : Rs. " << grandTotal << "\n";
        cout << "UPI Pay To   : " << cfg.upiId << "\n";
        cout << "=====================================\n";

        string receiptFile = generateHtmlReceipt(
            b, cfg, roomTotal, foodTotal, promoCode, discountAmt, gst, grandTotal, checkOutTime
        );
        cout << "Printable UPI QR Receipt saved to: " << receiptFile << "\n";

        ofstream hist(HISTORY_FILE.c_str(), ios::app);
        hist << fixed << setprecision(2)
             << b.roomNo << "|" << b.name << "|" << b.roomType
             << "|" << b.days << "|" << foodTotal << "|" << grandTotal << "|" << checkOutTime << "\n";
        hist.close();

        list.erase(list.begin() + idx);
        saveBookings(list);
        cout << "Room " << roomNo << " checked out and freed successfully!\n";

        int openNow = readInt("Open printable UPI QR receipt in browser now? (1 = Yes, 0 = No): ", 0, 1);
        if (openNow == 1) {
#ifdef _WIN32
            string cmd = "start \"\" \"" + receiptFile + "\"";
            system(cmd.c_str());
#endif
        }
    }

    void viewHistory() {
        ifstream fin(HISTORY_FILE.c_str());
        cout << "\n--- Checkout History & Revenue ---\n";

        if (!fin) {
            cout << "No checkout history recorded yet.\n";
            return;
        }

        string line;
        double totalRevenue = 0.0;
        int count = 0;

        cout << left
             << setw(7) << "Room"
             << setw(20) << "Guest Name"
             << setw(10) << "Type"
             << setw(6) << "Days"
             << setw(11) << "Food"
             << "Total Bill\n";
        cout << string(68, '-') << "\n";

        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string rStr, name, type, daysStr, foodStr, totalStr;
            if (getline(ss, rStr, '|') &&
                getline(ss, name, '|') &&
                getline(ss, type, '|') &&
                getline(ss, daysStr, '|') &&
                getline(ss, foodStr, '|') &&
                getline(ss, totalStr, '|')) {
                try {
                    double bill = stod(totalStr);
                    totalRevenue += bill;
                    count++;
                    cout << left
                         << setw(7) << rStr
                         << setw(20) << name.substr(0, 18)
                         << setw(10) << type
                         << setw(6) << daysStr
                         << setw(11) << ("Rs." + foodStr)
                         << "Rs. " << fixed << setprecision(2) << bill << "\n";
                } catch (...) {
                    // Skip malformed history row
                }
            }
        }

        if (count == 0) {
            cout << "No checkout history recorded yet.\n";
        } else {
            cout << string(68, '-') << "\n";
            cout << "Total Checkouts: " << count
                 << " | Total Revenue Earned: Rs. " << fixed << setprecision(2) << totalRevenue << "\n";
        }
    }

    void exportCsvReport() {
        vector<Booking> list = loadBookings();
        string csvFile = "hotel_report.csv";
        ofstream out(csvFile.c_str());

        out << "Room,Guest Name,Phone,Room Type,Rate/Day,Days,Food Bill,Est Subtotal,Check-In Time\n";
        for (size_t i = 0; i < list.size(); ++i) {
            const Booking& b = list[i];
            int sub = (b.ratePerDay * b.days) + b.foodBill;
            out << b.roomNo << ","
                << escapeCsv(b.name) << ","
                << escapeCsv(b.phone) << ","
                << escapeCsv(b.roomType) << ","
                << b.ratePerDay << ","
                << b.days << ","
                << b.foodBill << ","
                << sub << ","
                << escapeCsv(b.checkInTime) << "\n";
        }
        out.close();
        cout << "\nExported " << list.size() << " active booking(s) to " << csvFile << " (open in Excel / Google Sheets)!\n";
    }

    void configureSettings() {
        HotelConfig cfg = loadConfig();
        cout << "\n--- Hotel & UPI Settings ---\n";
        cout << "Current Hotel Name : " << cfg.hotelName << "\n";
        cout << "Current UPI ID     : " << cfg.upiId << "\n";

        cout << "New Hotel Name (leave blank to keep current): ";
        string newName;
        getline(cin, newName);
        if (!trim(newName).empty()) cfg.hotelName = trim(newName);

        cout << "New UPI ID for QR Bills (e.g. yourname@ybl, leave blank to keep current): ";
        string newUpi;
        getline(cin, newUpi);
        if (!trim(newUpi).empty()) cfg.upiId = trim(newUpi);

        saveConfig(cfg);
        cout << "Settings saved! Future invoices & UPI QR codes will use '"
             << cfg.hotelName << "' (" << cfg.upiId << ").\n";
    }

    void showMenu() {
        int choice = 0;
        do {
            cout << "\n=====================================\n";
            cout << "      HOTEL MANAGEMENT SYSTEM        \n";
            cout << "=====================================\n";
            cout << " 1. View Room Availability\n";
            cout << " 2. Book a Room\n";
            cout << " 3. Display All Bookings\n";
            cout << " 4. Search Guest (Room / Name / Phone)\n";
            cout << " 5. Order Food / Room Service\n";
            cout << " 6. Update Booking Details\n";
            cout << " 7. Checkout & Generate UPI QR Bill\n";
            cout << " 8. View Checkout History & Revenue\n";
            cout << " 9. Export Active Bookings to Excel (.csv)\n";
            cout << "10. Hotel & UPI Settings\n";
            cout << "11. Exit\n";
            cout << "-------------------------------------\n";

            choice = readInt("Enter your choice (1-11): ", 1, 11);

            switch (choice) {
                case 1: viewAvailability(); break;
                case 2: bookRoom(); break;
                case 3: displayAll(); break;
                case 4: searchBooking(); break;
                case 5: orderFood(); break;
                case 6: updateBooking(); break;
                case 7: checkoutRoom(); break;
                case 8: viewHistory(); break;
                case 9: exportCsvReport(); break;
                case 10: configureSettings(); break;
                case 11: cout << "Thank you for using Hotel Management System!\n"; break;
            }
        } while (choice != 11);
    }
};

int main() {
    Hotel h;
    h.showMenu();
    return 0;
}
