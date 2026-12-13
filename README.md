# Hotel Management System (C++)

A menu-driven **Hotel Management System** written in **C++** using Object-Oriented Programming (OOP) and File Handling (`fstream`). Originally started as a Class 12 console project and upgraded with live room availability tracking, room-service billing, promo discounts, Excel `.csv` export, and **printable HTML tax invoices with scannable UPI QR codes**.

---

## Features

- **Room Availability Map:** Shows `[FREE]` vs `[BOOKED]` across 15 rooms (`101–105` Standard `Rs. 1500/day`, `201–205` Deluxe `Rs. 2500/day`, `301–305` Suite `Rs. 4000/day`).
- **Book a Room with Timestamps:** Records check-in timestamp, validates 10-digit mobile numbers, rejects empty inputs, and prevents duplicate room bookings.
- **Flexible Guest Search:** Search active guests by **Room Number** or partial **Name / Phone** (case-insensitive).
- **Room Service / Food Ordering:** Add Breakfast, Lunch, Dinner, or Snacks directly to any occupied room's bill.
- **Promo Codes & GST Invoice:** Apply promo codes (`WELCOME10` = 10% off, `VIP20` = 20% off) before 12% GST calculation.
- **Printable HTML Invoice + Scannable UPI QR Code:** Generates `receipt_room_<no>.html` on checkout containing an itemized GST invoice, a **Print / Save as PDF** button, and a live **UPI QR Code** (`upi://pay?pa=...&am=...&cu=INR`) compatible with GPay, PhonePe, and Paytm.
- **Configurable Hotel & UPI Settings:** Customize your Hotel Name and UPI ID (`config.txt`) right from the menu.
- **Excel Export (`.csv`) & Revenue History:** Export active bookings to `hotel_report.csv` and inspect past checkouts & total revenue from `history.txt`.

---

## Concepts Used

- **C++ OOP:** `Hotel` class encapsulating hotel operations, `Booking` & `HotelConfig` structs
- **File Handling (`fstream`):** Persistent storage in `bookings.txt`, `history.txt`, `config.txt`, plus HTML & CSV file generation
- **STL & Validation:** `std::vector`, `std::stringstream`, `std::iomanip`, `std::ctime`, URL/HTML/CSV escaping, and safe numeric/phone input guards

---

## Compile & Run

```powershell
g++ -Wall -Wextra main.cpp -o hotel.exe
.\hotel.exe
```
