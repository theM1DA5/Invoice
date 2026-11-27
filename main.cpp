# include <iostream>
# include <windows.h>
# include <ctime>
# include <vector>
# include <limits>
# include <conio.h>
# include <algorithm>
# include <string>
using namespace std;

# define RESET  "\033[0m"
# define BOLD   "\033[1m"
# define CYAN   "\033[1;96m"
# define GREEN  "\033[92m"
# define YELLOW "\033[38;5;226m"
# define RED    "\033[38;5;196m"
# define GREY   "\033[38;2;80;80;80m"


class Date {
    public:
    int year = 0, month = 0, day = 0,
    hour = 0, min = 0, sec = 0;

    void show_info(const bool& d, const bool& t) {
        if (d) {
            cout << year + 1900 << '-';
            if ((month + 1) < 10) cout << 0 << month + 1; else cout << month + 1;
            cout << '-';
            if (day < 10) cout << 0 << day; else cout << day;
            cout << ' ';
        }
        
        if (t) {
            if (hour < 10) cout << 0 << hour; else cout << hour;
            cout << ':';
            if (min < 10) cout << 0 << min; else cout << min;
            cout << ':';
            if (sec < 10) cout << 0 << sec; else cout << sec;
        }
    }
};


bool ValidDate(const int& year,const int& month,const int& day) {
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap) daysInMonth[1] = 29;
    return day <= daysInMonth[month-1];
}


class Product {
    public:
    string category = "", name = "", serial = "";
    unsigned long buy_price = 0, sell_price = 0, profit = 0;
    int quantity = 0;

    void show_info_for_invoice(const bool& invoice_type) {
        cout << "---- Item ----" << endl;
        cout << "Product Name: " << name << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Unit Price: "; if (invoice_type) cout << sell_price; else cout << buy_price; cout << endl;
        cout << "Total Price: "; if (invoice_type) cout << quantity * sell_price; else cout << quantity * buy_price; cout << endl;
        cout << "--------------------------" << endl << endl;;
    }
    
    void show_mini(const bool& invoice_type, const bool& date_choice) {
        cout << "Name: " << name << "    " << "Price: ";
        if (date_choice) {if (invoice_type) cout << sell_price; else cout << buy_price; cout << "    ";}
        cout << "Quantity: " << quantity << endl;
    }
    
    void show_mini_sell() {
        cout << "Name: " << name << "    "  << "Stock: " << quantity << endl;
    }

    void show_info() {
        cout << "- - - - Product Information - - - -" << endl;
        cout << "Category:        " << category << endl;
        cout << "Product Name:    " << name << endl;
        cout << "Serial Number:   " << serial << endl;
        cout << "Quantity:        " << quantity << endl;
        cout << "Purchase Price:  " << buy_price << endl;
        cout << "Selling Price:   " << sell_price << endl;
        cout << "- - - - - - - - - - - - - - - - - -" << endl << endl;
    }

    bool operator==(const Product& p) {
        if (p.category == category &&
            p.name == name &&
            p.serial == serial) return true;
        return false;
    }
};


string zero_padding(const int& number) {
    string result = "";
    int tens = number / 10;      
    int ones = number % 10;      
    result += char(tens + '0');  
    result += char(ones + '0');   
    
    return result; 
}


class Invoice {
    public:
    Date date;
    vector<Product> invoice_vec;
    bool invoice_type = 0; // buy
    string id = "", name = "";
    unsigned long paid = 0, due = 0, total = 0;
    static unsigned long invoice_counter;

    Invoice() {++invoice_counter;}
    
    string id_generator() { 
        return to_string(date.year) + 
        zero_padding(date.month) + 
        zero_padding(date.day) + 
        zero_padding(date.hour) + 
        zero_padding(date.min) + 
        zero_padding(date.sec) + 
        to_string(invoice_counter);
    }
    
    unsigned long sum_cal() {
        unsigned long temp = 0;     
        if (invoice_type) {
            for (int i = 0; i < invoice_vec.size(); i++) {
                temp += (invoice_vec[i].sell_price * invoice_vec[i].quantity);
            }
        }
        else {
            for (int i = 0; i < invoice_vec.size(); i++) {
                temp += (invoice_vec[i].buy_price * invoice_vec[i].quantity);
            }
        }
        
        return temp;
    }

    void show_info() {
        cout << "-------- Invoice Details --------" << endl;
        cout << "Invoice type: "; if (invoice_type) cout << "Sales"; else cout << "Purchase"; cout << endl;
        cout << "Invoice Number: " << id << endl;
        cout << "Date: "; date.show_info(1, 1); cout << endl;
        if (invoice_type) cout << "Customer: "; else cout << "Supplier: "; cout << name << endl;
        cout << "-----------------------" << endl << endl;
        
        for (int i = 0; i < invoice_vec.size(); i++) {
            invoice_vec[i].show_info_for_invoice(invoice_type);
        }
        
        cout << "------ Summary ------" << endl;
        cout << "Amount Paid: " << paid << endl;
        cout << "Amount Due: " << due << endl;
        cout << "Total Amount: " << total << endl;
        cout << "-------------------" << endl;
    }
    
    void mini_show() {
        if (invoice_type) cout << "Customer: "; else cout << "Supplier: "; cout << name << "    ";
        cout << "Total Amount: " << total << "    ";
        cout << "Date: "; date.show_info(1, 1); cout << endl;
    }
};
unsigned long Invoice::invoice_counter = 0;


void print_current_date(const bool& d, const bool& t) {
    time_t currentTime;
    time(&currentTime);
    tm* localTime = localtime(&currentTime);
    
    if (d) {
        cout << localTime->tm_year + 1900 << '-'
        << localTime->tm_mon + 1 << '-'
        << localTime->tm_mday;
    }
    if (d && t) cout << ' ';
    if (t) {
        cout << localTime->tm_hour << ':'
        << localTime->tm_min << ':'
        << localTime->tm_sec;
    }
}


void return_date(Date& input, const bool& day, const bool& month,
    const bool& year, const bool& hms) {
    time_t currentTime;
    time(&currentTime);
    tm* localTime = localtime(&currentTime);
    
    if (month) input.month = localTime->tm_mon;
    if (day) input.day = localTime->tm_mday;
    if (year) input.year = localTime->tm_year;
    if (hms) {input.hour = localTime->tm_hour;
    input.min = localTime->tm_min;
    input.sec = localTime->tm_sec;}
}


string to_lowercase(string input) {
    for (char& c : input) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return input;
}


void clear_top_row(const int& n) {
    for (int i = 0; i < n; i++) 
        cout << "\033[2K" << "\033[1G" << "\033[1A";
    cout << "\033[2K" << "\033[1G";
}


bool is_number(const string& str) {
    if (str.empty()) return false;
    
    size_t i = 0;
    
    if (str[0] == '-') {
        if (str.length() == 1) return false;
        i = 1;
    }
    
    for (; i < str.length(); i++)
        if (!isdigit(static_cast<unsigned char>(str[i])))
            return false;
    return true;
}


bool search_by_name_invoice(const vector<Invoice>& vec, const string& str, vector<int>& in_vec) {
    bool found = 0;
    string str_temp = to_lowercase(str);
    string temp_name;
    for (int i = 0; i < vec.size(); i++) {
        temp_name = to_lowercase(vec[i].name);
        if (temp_name.find(str_temp) != string::npos) {
            found = 1;
            in_vec.push_back(i);        
        }
    }
    
    return found;
}


bool search_by_id_invoice(const vector<Invoice>& vec, const string& str, vector<int>& in_vec) {
    bool found = 0;
    for (int i = 0; i < vec.size(); i++) {
        if (str == vec[i].id) {
            found = 1;
            in_vec.push_back(i);        
        }
    }
    
    return found;
}


bool search_by_date_invoice(const vector<Invoice>& vec, const int& year, const int& month, const int& day,
    const bool& m, const bool& d, vector<int>& in_vec) {

    bool found = 0;
    if (m && d) {
        for (int i = 0; i < vec.size(); i++) {
            if (vec[i].date.year == year && vec[i].date.month == month && vec[i].date.day == day) {
                found = 1;
                in_vec.push_back(i);
            }
        }
    }        
    if (m && !d) {
        for (int i = 0; i < vec.size(); i++) {
            if (vec[i].date.year == year && vec[i].date.month == month) {
                found = 1;
                in_vec.push_back(i);
            }
        }
    }        
    if (!m && !d) {
        for (int i = 0; i < vec.size(); i++) {
            if (vec[i].date.year == year) {
                found = 1;
                in_vec.push_back(i);
            }
        }
    }       
    
    return found;
}


bool search_by_name_product(const vector<Product>& vec, const string& str, vector<int>& in_vec) {
    bool found = 0;
    string str_temp = to_lowercase(str);
    string temp_name;
    for (int i = 0; i < vec.size(); i++) {
        temp_name = to_lowercase(vec[i].name);
        if (temp_name.find(str_temp) != string::npos) {
            found = 1;
            in_vec.push_back(i);        
        }
    }
    
    return found;
}


bool search_by_serial_product(const vector<Product>& vec, const string& str, vector<int>& in_vec) {
    bool found = 0;
    for (int i = 0; i < vec.size(); i++) {
        if (str == vec[i].serial) {
            found = 1;
            in_vec.push_back(i);        
        }
    }
    
    return found;
}


bool serial_exists(const vector<Product>& vec, const string& serial) {
    for (const Product& pro : vec) {
        if (pro.serial == serial) return true;
    }
    return false;
}


void menu() {
    cout << "=========================" << endl;
    cout << "        Main Menu" << endl;
    cout << "=========================" << endl;
    
    cout << endl << "INVOICES" << endl;
    cout << "  1. Create New Invoice" << endl;
    cout << "  2. Edit Invoice" << endl;
    cout << "  3. Delete Invoice" << endl;
    cout << "  4. Sort Invoices" << endl;
    cout << "  5. Search Invoices" << endl;
    cout << "  6. Show All Invoices" << endl;
    
    cout << endl << "PRODUCTS" << endl;
    cout << "  7. Buy Product" << endl;
    cout << "  8. Sell Product" << endl;
    cout << "  9. Edit Product" << endl;
    cout << " 10. Delete Product" << endl;
    cout << " 11. Search Products" << endl;
    cout << " 12. Show All Products" << endl;
    
    cout << endl << "REPORTS & LOGS" << endl;
    cout << " 13. View Reports" << endl;
    cout << " 14. View System Logs" << endl;
    
    cout << endl << "SETTINGS" << endl;
    cout << " 15. Application Settings" << endl << endl;
}


// ---------------------------------- INVOICES ----------------------------------

void create_invoice(vector<Invoice>& vec, vector<Product>& product_vec) {
    Invoice temp;
    bool back = 0;
    bool use_current_date;
    for (int i = 0; i < 50; i++) cout << " ";
    cout << BOLD << "=== CREATE NEW INVOICE ===" << RESET << endl;
    cout << endl << "Please enter the required information" << endl << endl;
    
    // invoice type
    char temp_str;
    while (true) {
        cout << CYAN << "_ Invoice type: " << RESET << endl << "  1. Purchase" << endl << "  2. Sales" << endl << "  0. Back to main menu" << endl;
        temp_str = _getch();

        if (temp_str == '1' || temp_str == 'p' || temp_str == 'P') {
            temp.invoice_type = 0;
            clear_top_row(4);
            cout << CYAN << "_ Invoice type: " << RESET "Purchase" << endl << endl;
            break;
        }
        
        else if (temp_str == '2'|| temp_str == 's' || temp_str == 'S') {
            temp.invoice_type = 1;
            clear_top_row(4);
            cout << CYAN << "_ Invoice type: " << RESET << "Sales" << endl << endl;
            break;
        }
        
        else if (temp_str == '0' || temp_str == 'b' || temp_str == 'B') {back = 1; break;}
        
        else {
            clear_top_row(0); 
            cout << YELLOW << "Please choose a valid option" << RESET;
            Sleep(2000); 
            clear_top_row(4);
        }
    }
        
    // customer or supplier name
    if (!back) { 
        while (true) {
            if (!temp.invoice_type) cout << CYAN << "_ Supplier name: " << RESET; 
            else cout << CYAN << "_ Customer name: " << RESET;
            getline(cin, temp.name);
            
            if (temp.name.empty()) {
                cout << YELLOW << "Name can not be empty" << RESET;
                Sleep(2000);
                clear_top_row(1);
            }    
            else break;
        }
    }
    
    // date
    if (!back) {
        cout << endl;
        cout << CYAN << "_ Invoice date: " << RESET << endl;
        char date_choice;
        while (true) {
            cout << "   Use today's date? ";
            date_choice = _getch();
            if (date_choice == 'y' || date_choice == 'Y' || date_choice == '1') {
                clear_top_row(1);
                use_current_date = 1;
                cout << CYAN << "_ Invoice date: " << RESET;
                print_current_date(1, 0);
                cout << " (Today)" << endl;
                break;
            }
            else if(date_choice == 'n' || date_choice == 'N' || date_choice == '0') {
                clear_top_row(1);
                use_current_date = 0;
                break;
            }
            else {
                clear_top_row(0);
                cout << YELLOW << "Please choose a valid option" << RESET;
                Sleep(2000);
                clear_top_row(0);
            }
        }

        if (!use_current_date) {
            invalid_date:
            
            // year
            char y1, y2, y3, y4, y5;
            while (true) {
                invalid_number_year:
                cout << "Date: " << GREY << "YYYY" << "-" << "MM" << "-" << "DD" << RESET;
                cout << "\033[7G";

                while (true) {
                    c1_y:
                    y1 = _getch();
                    if (y1 == 13) {
                        cout << endl << YELLOW << "This field cannot be empty" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y1)) {
                        cout << y1;
                        break;
                    }
                }
                while (true) {
                    c2_y:
                    y2 = _getch();
                    if (y2 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c1_y;
                    }
                    else if (y2 == 13) {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y2)) {
                        cout << y2;
                        break;
                    }
                }
                while (true) {
                    c3_y:
                    y3 = _getch();
                    if (y3 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c2_y;
                    }
                    else if (y3 == 13) {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y3)) {
                        cout << y3;
                        break;
                    }
                }
                while (true) {
                    c4_y:
                    y4 = _getch();
                    if (y4 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c3_y;
                    }
                    else if (isdigit(y4)) {
                        cout << y4;
                        break;
                    }
                }
                while (true) {
                    c5_y:
                    y5 = _getch();
                    if (y5 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c4_y;
                    }
                    else if (y5 == 13 || y5 == '-') break;
                }

                string y{y1, y2, y3, y4};
                if (1900 <= stoi(y) && stoi(y) <= 2100) {temp.date.year = stoi(y) - 1900; break;}
                else {
                    cout << endl << YELLOW << "Invalid number" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
            } 

            // month
            char m1, m2, m3;
            cout << "\033[2K" << "\033[1G";
            while (true) {
                invalid_number_month:
                cout << "Date: " << temp.date.year + 1900 << "-" << GREY << "MM" << "-" << "DD" << RESET;
                cout << "\033[12G";

                while (true) {
                    c1_m:
                    m1 = _getch();
                    if (m1 == 13) {
                        cout << endl << YELLOW << "This field cannot be empty" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_month;
                    }
                    else if (m1 == 8) {
                        cout << GREY << "\b-\b" << RESET;
                        goto c5_y;
                    }
                    else if (isdigit(m1)) {
                        cout << m1;
                        break;
                    }
                }
                while (true) {
                    c2_m:
                    m2 = _getch();
                    if (m2 == 8) {
                        cout << GREY << "\bM\b" << RESET;
                        goto c1_m;
                    }
                    else if (m2 == 13 && m1 == '0') {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_month;
                    }
                    else if (m2 == 13 && m1 != '0') {
                        cout << "\033[12G" << '0' << m1;
                        goto string_m;
                    }
                    else if (isdigit(m2)) {
                        cout << m2;
                        break;
                    }
                }
                while (true) {
                    c3_m:
                    m3 = _getch();
                    if (m3 == 8) {
                        cout << GREY << "\bM\b" << RESET;
                        goto c2_m;
                    }
                    else if (m3 == 13 || m3 == '-') break;
                }

                string_m:
                string m{m1, m2};
                if (1 <= stoi(m) && stoi(m) <= 12) {temp.date.month = stoi(m) - 1; break;}
                else {
                    cout << endl << YELLOW << "Invalid number" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
            }
            
            // day
            char d1, d2, d3;
            cout << "\033[2K" << "\033[1G";
            while (true) {
                invalid_number_day:
                cout << "Date: " << temp.date.year + 1900 << "-" << zero_padding(temp.date.month + 1) << "-" << GREY << "DD" << RESET;
                cout << "\033[15G";

                while (true) {
                    c1_d:
                    d1 = _getch();
                    if (d1 == 13) {
                        cout << endl << YELLOW << "This field cannot be empty" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_day;
                    }
                    else if (d1 == 8) {
                        cout << GREY << "\b-\b" << RESET;
                        goto c3_m;
                    }
                    else if (isdigit(d1)) {
                        cout << d1;
                        break;
                    }
                }
                while (true) {
                    c2_d:
                    d2 = _getch();
                    if (d2 == 8) {
                        cout << GREY << "\bD\b" << RESET;
                        goto c1_d;
                    }
                    else if (d2 == 13 && d1 == '0') {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_day;
                    }
                    else if (d2 == 13 && d1 != '0') {
                        cout << "\b0" << d1;
                        goto string_d;
                    }
                    else if (isdigit(d2)) {
                        cout << d2;
                        break;
                    }
                }
                while (true) {
                    d3 = _getch();
                    if (d3 == 8) {
                        cout << GREY << "\bD\b" << RESET;
                        goto c2_d;
                    }
                    else if (d3 == 13 || d3 == '-') break;
                }

                string_d:
                string d{d1, d2};
                if (ValidDate(temp.date.year + 1900, temp.date.month + 1, stoi(d))) {
                    temp.date.day = stoi(d); 
                    break;
                }
                else {
                    cout << endl << YELLOW << "Invalid date" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                    goto invalid_date;
                }
            }

            return_date(temp.date, 0, 0, 0, 1);
            clear_top_row(0);
            cout << CYAN << "_ Invoice date: " << RESET; temp.date.show_info(1, 0); cout << endl;
        }
        if (use_current_date) return_date(temp.date, 1, 1, 1, 1);
        temp.id = temp.id_generator();

        // ------ add items --------
        // buy invoice 
        if (!temp.invoice_type) {
            char select;
            vector<Product> temp_vec;
            cout << endl << CYAN << "_ Invoice items:" << RESET << endl;
            while (true) {
                cout << "    Select an option: " << endl;
                cout << "      + Add a item to invoice" << endl;
                cout << "      - Delete the last added product" << endl;
                cout << "      * Save items and continue" << endl;
                cout << "      0. Back to main menu" << endl;
                select = _getch();
                
                if (select == '+' || select == '1' || select == 'a' || select == 'A') {
                    Product p_temp;
                    string category, name, serial, price_str, qua_str;
                    clear_top_row(5);
                    
                    while (true) {
                        cout << "  + Product category: "; 
                        getline(cin, category);
                        if (category.empty()) {
                            clear_top_row(0);
                            cout << YELLOW << "This field cannot be empty" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    
                    while (true) {
                        cout << "    Product name:     ";
                        getline(cin, name);
                        if (name.empty()) {
                            clear_top_row(0);
                            cout << YELLOW << "This field cannot be empty" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    

                    cout << "    Product serial:   ";
                    getline(cin, serial);
                    
                    while (true) {
                        cout << "    Product price:    ";
                        getline(cin, price_str);
                        if (price_str.empty()) {
                            clear_top_row(0);
                            cout << YELLOW << "This field cannot be empty" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else if (!is_number(price_str)) {
                            clear_top_row(0);
                            cout << RED << "Invalid input, please enter number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else if (is_number(price_str) && price_str[0] == '-') {
                            clear_top_row(0);
                            cout << YELLOW << "Invalid number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    unsigned long price = stoul(price_str);
                    
                    while (true) {
                        cout << "    Quantity:         ";
                        getline(cin, qua_str);
                        if (qua_str.empty()) {
                            clear_top_row(0);
                            cout << YELLOW << "This field cannot be empty" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else if (!is_number(qua_str)) {
                            clear_top_row(0);
                            cout << RED << "Invalid input, please enter number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else if (stoi(qua_str) < 0) {
                            clear_top_row(0); 
                            cout << YELLOW << "Invalid number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }

                        else {
                            int index = -1, qua = stoi(qua_str);
                            for (int i = 0; i < temp_vec.size(); i++) {
                                if (temp_vec[i].category == category && temp_vec[i].name == name && temp_vec[i].serial == serial) {
                                    index = i;
                                    break;
                                }
                            }

                            if (index > -1) {
                                temp_vec[index].quantity += qua;
                            }
                            else {                                
                                p_temp.category = category;
                                p_temp.name = name;
                                p_temp.serial = serial;
                                p_temp.buy_price = price;
                                p_temp.quantity = qua;
                                
                                temp_vec.push_back(p_temp);
                            }
                            cout << endl;
                            break;
                        }
                    }
                }

                else if (select == '-' || select == 'd' || select == 'D' || select == '2') {
                    char DeLast;
                    clear_top_row(5);
                    while (true) {
                        cout << "    Delete the last product added to the invoice? ";
                        DeLast = _getch();

                        if (DeLast == 'y'  || DeLast == 'Y' || DeLast == '1') {
                            temp_vec.pop_back();
                            clear_top_row(6);
                            break;
                        }
                        else if (DeLast == 'n'  || DeLast == 'N' || DeLast == '0') break;
                        else {
                            cout << YELLOW << "Please choose a valid option" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }                        
                    }
                }
                
                else if (select == '*' || select == 's' || select == 'S' || select == '3') {
                    temp.invoice_vec.insert(temp.invoice_vec.end(), temp_vec.begin(), temp_vec.end());
                    clear_top_row(5);
                    cout << GREEN << "  Saved" << RESET << endl << endl;
                    break;
                }
                
                else if (select == '0' || select == 'b' || select == 'B') {
                    back = 1;
                    clear_top_row(5);
                    break;
                }
                
                else {
                    cout << YELLOW << "Please choose a valid option" << RESET;
                    Sleep(2000);
                    clear_top_row(5);
                }
            }
        }
        
        // sell invoice
        if (temp.invoice_type) {
            char select;
            vector<Product> temp_vec;
            cout << endl << CYAN << "_ Invoice items:" << RESET << endl;
            while (true) {
                cout << "    Select an option: " << endl;
                cout << "      + Add a item to invoice" << endl;
                cout << "      - Delete the last added product" << endl;
                cout << "      * Save items and continue" << endl;
                cout << "      0. Back to main menu" << endl;
                select = _getch();

                // choose item
                if (select == '+' || select == '1' || select == 'a' || select == 'A') {
                    string name, price_str, q_str;
                    bool found = 0;
                    clear_top_row(5);
                    
                    while (true) {
                        cout << "  - Product name:     ";
                        getline(cin, name);
                        if (name.empty()) {
                            clear_top_row(0);
                            cout << YELLOW << "This field cannot be empty" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    
                    // find and show
                    vector<int> in_vec;
                    if (search_by_name_product(product_vec, name, in_vec)) {
                        found = 1;
                        cout << endl;
                        for (int i = 0; i < in_vec.size(); i++) {
                            if (i < 10) cout << "    "; else cout << "   ";
                            cout << i + 1 << ". "; product_vec[in_vec[i]].show_mini_sell();
                        }
                    }
                    else {
                        cout << RED << "  Not found" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                    }

                    if (found) {  
                        // get
                        cout << endl;
                        string number_str;
                        while (true) {
                            cout << "Which product would you like to sell? ";
                            getline(cin, number_str);
                            if (number_str.empty()) {
                                clear_top_row(0);
                                cout << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (!is_number(number_str)) {
                                clear_top_row(0);
                                cout << RED << "Invalid input, please enter number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (stoi(number_str) > in_vec.size() || stoi(number_str) < 1) {
                                clear_top_row(0); 
                                cout << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else {
                                clear_top_row(1);
                                break;
                            }
                        }
                        int number = stoi(number_str) - 1;
                        clear_top_row(in_vec.size() + 1);
                        cout << "    "; product_vec[in_vec[number]].show_mini_sell(); cout << endl;


                        // price
                        while (true) {
                            cout << "    Product price:    ";
                            getline(cin, price_str);
                            if (price_str.empty()) {
                                clear_top_row(0);
                                cout << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (!is_number(price_str)) {
                                clear_top_row(0);
                                cout << RED << "Invalid input, please enter number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (is_number(price_str) && price_str[0] == '-') {
                                clear_top_row(0);
                                cout << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else break;
                        }
                        unsigned long price = stoul(price_str);

                        // quantity
                        while (true) {
                            cout << "    Quantity:         ";
                            getline(cin, q_str);
                            if (q_str.empty()) {
                                clear_top_row(0);
                                cout << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (!is_number(q_str)) {
                                clear_top_row(0);
                                cout << RED << "Invalid input, please enter number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else if (stoi(q_str) < 0) {
                                clear_top_row(0); 
                                cout << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                            }
                            else {
                                int index = -1, q = stoi(q_str);
                                for (int i = 0; i < temp_vec.size(); i++) {
                                    if (temp_vec[i] == product_vec[in_vec[number]] && temp_vec[i].sell_price == price) {
                                        index = i;
                                        break;
                                    }
                                } 
                                
                                if (index > -1) {
                                    if (temp_vec[index].quantity + q <= product_vec[in_vec[number]].quantity) {
                                        temp_vec[index].quantity += q;
                                        break;
                                    }
                                    else {
                                        clear_top_row(0); 
                                        cout << YELLOW << "Invalid number. Max available: " << RESET << 
                                            product_vec[in_vec[number]].quantity - temp_vec[index].quantity;
                                        clear_top_row(1);
                                    }
                                }
                                
                                else {
                                    if (q <= product_vec[in_vec[number]].quantity) {
                                        temp_vec.push_back(product_vec[in_vec[number]]);
                                        temp_vec[temp_vec.size() - 1].quantity = q;
                                        temp_vec[temp_vec.size() - 1].sell_price = price;
                                        break;
                                    }
                                    else {
                                        clear_top_row(0); 
                                        cout << YELLOW << "Invalid number. Max available: " << RESET << product_vec[in_vec[number]].quantity;
                                        Sleep(2000);
                                        clear_top_row(1);
                                    }
                                } 
                            }
                        }
                        clear_top_row(6);
                        cout << "  - Product name:     " << product_vec[in_vec[number]].name << endl;
                        cout << "    Product price:    " << price << endl;
                        cout << "    Quantity:         " << q_str << endl << endl;
                    }
                }

                else if (select == '-' || select == 'd' || select == 'D' || select == '2') {
                    char DeLast;
                    clear_top_row(5);
                    while (true) {
                        cout << "    Delete the last product added to the invoice? ";
                        DeLast = _getch();

                        if (DeLast == 'y'  || DeLast == 'Y' || DeLast == '1') {
                            temp_vec.pop_back();
                            clear_top_row(4);
                            break;
                        }
                        else if (DeLast == 'n'  || DeLast == 'N' || DeLast == '0') break;
                        else {
                            cout << YELLOW << "Please choose a valid option" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }                        
                    }
                }

                else if (select == '*' || select == 's' || select == 'S' || select == '3') {
                    temp.invoice_vec.insert(temp.invoice_vec.end(), temp_vec.begin(), temp_vec.end());
                    clear_top_row(4);
                    cout << GREEN << "  Saved" << RESET << endl << endl;
                    break;
                }

                else if (select == '0' || select == 'b' || select == 'B') {
                    back = 1;
                    clear_top_row(4);
                    break;
                }

                else {
                    clear_top_row(0);
                    cout << YELLOW << "Please choose a valid option" << RESET;
                    Sleep(2000);
                    clear_top_row(4);
                }
            }
        }
    }
    
    // money
    if (!back) {
        string paid_str;
        while (true) {
            cout << CYAN << "_ Amount Paid: " << RESET;
            getline(cin, paid_str);
            if (paid_str.empty()) {
                clear_top_row(0);
                cout << YELLOW << "This field cannot be empty" << RESET;
                Sleep(2000);
                clear_top_row(1);
            }
            else if (!is_number(paid_str)) {
                clear_top_row(0);
                cout << RED << "Invalid input, please enter number" << RESET;
                Sleep(2000);
                clear_top_row(1);
            }
            else if (is_number(paid_str) && paid_str[0] == '-') {
                clear_top_row(0);
                cout << YELLOW << "Invalid number" << RESET;
                Sleep(2000);
                clear_top_row(1);
            }
            else {
                temp.paid = stoul(paid_str);
                break;
            }
        }
        
        temp.total = temp.sum_cal();
        if (temp.total > temp.paid) temp.due = temp.total - temp.paid;
    }

    if (!back) {
        // push to vector
        vec.push_back(temp);
        if (!temp.invoice_type) {
            for (Product& invoice_item : temp.invoice_vec) {
                bool found = 0;
                for (Product& stock_item : product_vec) {
                    if (stock_item == invoice_item && stock_item.buy_price == invoice_item.buy_price) {
                        stock_item.quantity += invoice_item.quantity;
                        found = 1;
                        break;
                    }
                }
                if (!found) product_vec.push_back(invoice_item);
            }
        }
        
        if (temp.invoice_type) {
            for (Product& invoice_item : temp.invoice_vec) {
                for (Product& stock_item : product_vec) {
                    if (stock_item == invoice_item && stock_item.buy_price == invoice_item.buy_price) {
                        stock_item.quantity -= invoice_item.quantity;
                        break;
                    }
                }
            }
        }
    
        system("cls");
        cout << GREEN << BOLD << "Invoice successfully added" << RESET;
        Sleep(2000);
    }
}
    
    
void edit_invoice(vector<Invoice>& vec, vector<Product>& product_vec) {
    for (int i = 0; i < 50; i++) cout << " ";
    cout << BOLD << "=== EDIT INVOICE ===" << RESET << endl << endl;
    
    char by;
    bool run = 0;
    vector<int> temp_vec_in;
    while (true) {
        not_found:
        cout << CYAN << "_ Search by: " << RESET << endl;
        cout << "    1. Name (Customer/Supllier)" << endl;
        cout << "    2. Id" << endl;
        cout << "    3. Date" << endl;
        cout << "    0. Back to main menu" << endl;
        
        run = 0;
        temp_vec_in.clear();
        by = _getch();

        if (by == '1' || by == 'n' || by == 'N') {
            string name;
            clear_top_row(5);
            cout << CYAN << "_ Search by: " << RESET << "Name" << endl << endl;
            
            while (true) {
                cout << "    Name: ";
                getline(cin, name);
                if (name.empty()) {
                    clear_top_row(0);
                    cout << YELLOW << "This field cannot be empty" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
                else break;
            }
            
            if (search_by_name_invoice(vec, name, temp_vec_in)) {
                cout << endl;
                run = 1;
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "    "; else cout << "   ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << RED << "  Not found" << RESET;
                Sleep(2000);
                clear_top_row(3);
                goto not_found;
            }
        }
        
        else if (by == '2' || by == 'i' || by == 'I') {
            string id;
            clear_top_row(5);
            cout << CYAN << "_ Search by: " << RESET << "Id" << endl << endl;
            
            while (true) {
                cout << "    Id: ";
                getline(cin, id);
                if (id.empty()) {
                    clear_top_row(0);
                    cout << YELLOW << "This field cannot be empty" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
                else break;
            }
            
            if (search_by_id_invoice(vec, id, temp_vec_in)) {
                cout << endl;
                run = 1;
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "    "; else cout << "   ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << RED << "  Not found" << RESET;
                Sleep(2000);
                clear_top_row(3);
                goto not_found;
            }
        }
        
        else if (by == '3' || by == 'd' || by == 'D') {
            string year = "0", month = "0", day = "0";
            bool m = 1, d = 1;
            clear_top_row(5);
            cout << CYAN << "_ Search by: " << RESET << "Date" << endl << endl;
            invalid_date:
            
            // year
            char y1, y2, y3, y4, y5;
            while (true) {
                invalid_number_year:
                cout << "    Date: " << GREY << "YYYY" << "-" << "MM" << "-" << "DD" << RESET;
                cout << "\033[11G";

                while (true) {
                    c1_y:
                    y1 = _getch();
                    if (y1 == 13) {
                        cout << endl << YELLOW << "This field cannot be empty" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y1)) {
                        cout << y1;
                        break;
                    }
                }
                while (true) {
                    c2_y:
                    y2 = _getch();
                    if (y2 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c1_y;
                    }
                    else if (y2 == 13) {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y2)) {
                        cout << y2;
                        break;
                    }
                }
                while (true) {
                    c3_y:
                    y3 = _getch();
                    if (y3 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c2_y;
                    }
                    else if (y3 == 13) {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                        goto invalid_number_year;
                    }
                    else if (isdigit(y3)) {
                        cout << y3;
                        break;
                    }
                }
                while (true) {
                    c4_y:
                    y4 = _getch();
                    if (y4 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c3_y;
                    }
                    else if (isdigit(y4)) {
                        cout << y4;
                        break;
                    }
                }
                while (true) {
                    c5_y:
                    y5 = _getch();
                    if (y5 == 8) {
                        cout << GREY << "\bY\b" << RESET;
                        goto c4_y;
                    }
                    else if (y5 == 13 || y5 == '-') break;
                }

                string y{y1, y2, y3, y4};
                if (1900 <= stoi(y) && stoi(y) <= 2100) {year = to_string(stoi(y) - 1900); break;}
                else {
                    cout << endl << YELLOW << "Invalid number" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
            } 
            
            // month
            char m1, m2, m3;
            bool valid = 0;
            invalid_number_month:
            while (true) {
                cout << "\033[2K" << "\033[1G";
                cout << "    Date: " << stoi(year) + 1900 << "-" << GREY << "MM" << "-" << "DD" << RESET;
                cout << "\033[16G";
                
                c1_m:
                m1 = _getch();
                if (m1 == 13) {
                    m = 0;
                    break;
                }
                else if (m1 == 8) {
                    cout << GREY << "\b-\b" << RESET;
                    goto c5_y;
                }
                else if (isdigit(m1)) {
                    cout << m1;
                    while (true) {
                        c2_m:
                        m2 = _getch();
                        if (m2 == 8) {
                            cout << GREY << "\bM\b" << RESET;
                            goto c1_m;
                        }
                        else if (m2 == 13 && m1 == '0') {
                            cout << endl << YELLOW << "Invalid number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                            goto invalid_number_month;
                        }
                        else if (m2 == 13 && m1 != '0') {
                            cout << "\033[16G" << '0' << m1;
                            goto string_m;
                        }
                        else if (isdigit(m2)) {
                            cout << m2;
                            break;
                        }
                    }
                    while (true) {
                        c3_m:
                        m3 = _getch();
                        if (m3 == 8) {
                            cout << GREY << "\bM\b" << RESET;
                            goto c2_m;
                        }
                        else if (m3 == 13 || m3 == '-') break;
                    }

                    string_m:
                    string m{m1, m2};
                    if (1 <= stoi(m) && stoi(m) <= 12) {
                        month = to_string(stoi(m) - 1); 
                        valid = 1;
                        break;
                    }
                    else {
                        cout << endl << YELLOW << "Invalid number" << RESET;
                        Sleep(2000);
                        clear_top_row(1);
                    }
                }
                if (valid) break;
            }  

            if (m) {
                // day
                char d1, d2, d3;
                valid = 0;
                invalid_number_day:
                while (true) {
                    cout << "\033[2K" << "\033[1G";
                    cout << "    Date: " << stoi(year) + 1900 << "-" << zero_padding(stoi(month) + 1) << "-" << GREY << "DD" << RESET;
                    cout << "\033[19G";
                    
                    c1_d:
                    d1 = _getch();
                    if (d1 == 13) {
                        d = 0;
                        break;
                    }
                    else if (d1 == 8) {
                        cout << GREY << "\b-\b" << RESET;
                        goto c3_m;
                    }
                    else if (isdigit(d1)) {
                        cout << d1;
                        while (true) {
                            c2_d:
                            d2 = _getch();
                            if (d2 == 8) {
                                cout << GREY << "\bD\b" << RESET;
                                goto c1_d;
                            }
                            else if (d2 == 13 && d1 == '0') {
                                cout << endl << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_day;
                            }
                            else if (d2 == 13 && d1 != '0') {
                                cout << "\033[19G" << '0' << d1;
                                goto string_d;
                            }
                            else if (isdigit(d2)) {
                                cout << d2;
                                break;
                            }
                        }
                        while (true) {
                            d3 = _getch();
                            if (d3 == 8) {
                                cout << GREY << "\bD\b" << RESET;
                                goto c2_d;
                            }
                            else if (d3 == 13 || d3 == '-') break;
                        }

                        string_d:
                        string d{d1, d2};
                        if (ValidDate(stoi(year) + 1900, stoi(month) + 1, stoi(d))) {
                            day = d; 
                            valid = 1;
                            break;
                        }
                        else {
                            cout << endl << YELLOW << "  Invalid date" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                            goto invalid_date;
                        }
                    }
                    if (valid) break;
                }
            } else d = 0;
            
            if (search_by_date_invoice(vec, stoi(year), stoi(month), stoi(day), m, d, temp_vec_in)) {
                cout << endl << endl;
                run = 1;
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << endl << RED << "  Not found" << RESET;
                Sleep(2000);
                clear_top_row(3);
                goto not_found;
            }
        }

        else if (by == '0' || by == 'b' || by == 'B') break;

        if (run) {
            string number_str;
            cout << endl;
            while (true) {
                cout << "Which invoice would you like to edit? ";
                getline(cin, number_str);
                if (number_str.empty()) {
                    clear_top_row(0);
                    cout << YELLOW << "This field cannot be empty" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
                else if (!is_number(number_str)) {
                    clear_top_row(0);
                    cout << RED << "Invalid input, please enter number" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
                else if (stoi(number_str) > temp_vec_in.size() || stoi(number_str) < 1) {
                    clear_top_row(0); 
                    cout << YELLOW << "Invalid number" << RESET;
                    Sleep(2000);
                    clear_top_row(1);
                }
                else break;
            }
            int number = stoi(number_str) - 1;
            clear_top_row(7);

            // -------- edit invoice ----------
            bool back = 0;
            bool use_current_date;
            Invoice temp_edit_invoice = vec[temp_vec_in[number]];
            cout << BOLD << "- - - - - - - - Invoice Details - - - - - - - -" << RESET << endl << endl;
            
            // invoice type
            cout << CYAN << "_ Invoice type:  " << RESET;
            if (temp_edit_invoice.invoice_type) cout << "Sales"; else cout << "Purchase"; cout << endl;

            // invoice name
            string str_for_name, old_name = temp_edit_invoice.name;
            cout << endl; if (temp_edit_invoice.invoice_type) cout << "Current customer: ";else cout << "Current supplier: ";
            cout << temp_edit_invoice.name << endl;
            if (!temp_edit_invoice.invoice_type) cout << "New supplier name: "; else cout << "New customer name: ";
            getline(cin, str_for_name);
            if (!str_for_name.empty()) temp_edit_invoice.name = str_for_name;
            clear_top_row(2);
            if (temp_edit_invoice.invoice_type) cout << CYAN << "_ Customer name: " << RESET;
            else cout << CYAN << "_ Supplier name: " << RESET;
            if (str_for_name.empty() || str_for_name == old_name) cout << old_name << endl;
            if (!str_for_name.empty() && str_for_name != old_name) cout << old_name << " => " << str_for_name << endl;

            // invoice date
            cout << endl;
            cout << "Current invoice date: "; temp_edit_invoice.date.show_info(1, 0); cout << endl;
            cout << "New invoice date: " << endl;
            char date_choice;
            while (true) {
                cout << "  Use today's date? ";
                date_choice = _getch();
                if (date_choice == 'y' || date_choice == 'Y' || date_choice == '1') {
                    clear_top_row(2);
                    use_current_date = 1;
                    cout << CYAN << "_ Invoice date:  " << RESET; temp_edit_invoice.date.show_info(1, 0); 
                    cout << "=> "; print_current_date(1, 0); cout << " (Today)" << endl;
                    break;
                }
                else if(date_choice == 'n' || date_choice == 'N' || date_choice == '0') {
                    clear_top_row(1);
                    use_current_date = 0;
                    break;
                }
                else if (date_choice == 13) {
                    clear_top_row(2);
                    cout << CYAN << "_ Invoice date:  " << RESET; temp_edit_invoice.date.show_info(1, 0); cout << endl;
                    break; 
                }
                else {
                    clear_top_row(0);
                    cout << YELLOW << "Please choose a valid option" << RESET;
                    Sleep(2000);
                    clear_top_row(0);
                }
            }

            if (date_choice != 13) {
                if (!use_current_date) {
                    Date temp_date = temp_edit_invoice.date;
                    invalid_date_run:
                    
                    // year
                    char y1, y2, y3, y4, y5;
                    while (true) {
                        invalid_number_year_run:
                        cout << "Date: " << GREY << "YYYY" << "-" << "MM" << "-" << "DD" << RESET;
                        cout << "\033[7G";

                        while (true) {
                            c1_y_r:
                            y1 = _getch();
                            if (y1 == 13) {
                                cout << endl << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_year_run;
                            }
                            else if (isdigit(y1)) {
                                cout << y1;
                                break;
                            }
                        }
                        while (true) {
                            c2_y_r:
                            y2 = _getch();
                            if (y2 == 8) {
                                cout << GREY << "\bY\b" << RESET;
                                goto c1_y_r;
                            }
                            else if (y2 == 13) {
                                cout << endl << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_year_run;
                            }
                            else if (isdigit(y2)) {
                                cout << y2;
                                break;
                            }
                        }
                        while (true) {
                            c3_y_r:
                            y3 = _getch();
                            if (y3 == 8) {
                                cout << GREY << "\bY\b" << RESET;
                                goto c2_y_r;
                            }
                            else if (y3 == 13) {
                                cout << endl << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_year_run;
                            }
                            else if (isdigit(y3)) {
                                cout << y3;
                                break;
                            }
                        }
                        while (true) {
                            c4_y_r:
                            y4 = _getch();
                            if (y4 == 8) {
                                cout << GREY << "\bY\b" << RESET;
                                goto c3_y_r;
                            }
                            else if (isdigit(y4)) {
                                cout << y4;
                                break;
                            }
                        }
                        while (true) {
                            c5_y_r:
                            y5 = _getch();
                            if (y5 == 8) {
                                cout << GREY << "\bY\b" << RESET;
                                goto c4_y_r;
                            }
                            else if (y5 == 13 || y5 == '-') break;
                        }

                        string y{y1, y2, y3, y4};
                        if (1900 <= stoi(y) && stoi(y) <= 2100) {temp_edit_invoice.date.year = stoi(y) - 1900; break;}
                        else {
                            cout << endl << YELLOW << "Invalid number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                    } 

                    // month
                    char m1, m2, m3;
                    cout << "\033[2K" << "\033[1G";
                    while (true) {
                        invalid_number_month_run:
                        cout << "Date: " << temp_edit_invoice.date.year + 1900 << "-" << GREY << "MM" << "-" << "DD" << RESET;
                        cout << "\033[12G";

                        while (true) {
                            c1_m_r:
                            m1 = _getch();
                            if (m1 == 13) {
                                cout << endl << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_month_run;
                            }
                            else if (m1 == 8) {
                                cout << GREY << "\b-\b" << RESET;
                                goto c5_y_r;
                            }
                            else if (isdigit(m1)) {
                                cout << m1;
                                break;
                            }
                        }
                        while (true) {
                            c2_m_r:
                            m2 = _getch();
                            if (m2 == 8) {
                                cout << GREY << "\bM\b" << RESET;
                                goto c1_m_r;
                            }
                            else if (m2 == 13 && m1 == '0') {
                                cout << endl << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_month_run;
                            }
                            else if (m2 == 13 && m1 != '0') {
                                cout << "\033[12G" << '0' << m1;
                                goto string_m_r;
                            }
                            else if (isdigit(m2)) {
                                cout << m2;
                                break;
                            }
                        }
                        while (true) {
                            c3_m_r:
                            m3 = _getch();
                            if (m3 == 8) {
                                cout << GREY << "\bM\b" << RESET;
                                goto c2_m_r;
                            }
                            else if (m3 == 13 || m3 == '-') break;
                        }

                        string_m_r:
                        string m{m1, m2};
                        if (1 <= stoi(m) && stoi(m) <= 12) {temp_edit_invoice.date.month = stoi(m) - 1; break;}
                        else {
                            cout << endl << YELLOW << "Invalid number" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                        }
                    }
                    
                    // day
                    char d1, d2, d3;
                    cout << "\033[2K" << "\033[1G";
                    while (true) {
                        invalid_number_day_run:
                        cout << "Date: " << temp_edit_invoice.date.year + 1900 << "-" << 
                            zero_padding(temp_edit_invoice.date.month + 1) << "-" << GREY << "DD" << RESET;
                        cout << "\033[15G";

                        while (true) {
                            c1_d_r:
                            d1 = _getch();
                            if (d1 == 13) {
                                cout << endl << YELLOW << "This field cannot be empty" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_day_run;
                            }
                            else if (d1 == 8) {
                                cout << GREY << "\b-\b" << RESET;
                                goto c3_m_r;
                            }
                            else if (isdigit(d1)) {
                                cout << d1;
                                break;
                            }
                        }
                        while (true) {
                            c2_d_r:
                            d2 = _getch();
                            if (d2 == 8) {
                                cout << GREY << "\bD\b" << RESET;
                                goto c1_d_r;
                            }
                            else if (d2 == 13 && d1 == '0') {
                                cout << endl << YELLOW << "Invalid number" << RESET;
                                Sleep(2000);
                                clear_top_row(1);
                                goto invalid_number_day_run;
                            }
                            else if (d2 == 13 && d1 != '0') {
                                cout << "\b0" << d1;
                                goto string_d_r;
                            }
                            else if (isdigit(d2)) {
                                cout << d2;
                                break;
                            }
                        }
                        while (true) {
                            d3 = _getch();
                            if (d3 == 8) {
                                cout << GREY << "\bD\b" << RESET;
                                goto c2_d_r;
                            }
                            else if (d3 == 13 || d3 == '-') break;
                        }

                        string_d_r:
                        string d{d1, d2};
                        if (ValidDate(temp_edit_invoice.date.year + 1900, temp_edit_invoice.date.month + 1, stoi(d))) {
                            temp_edit_invoice.date.day; 
                            break;
                        }
                        else {
                            cout << endl << YELLOW << "Invalid date" << RESET;
                            Sleep(2000);
                            clear_top_row(1);
                            goto invalid_date_run;
                        }
                    }

                    return_date(temp_edit_invoice.date, 0, 0, 0, 1);
                    clear_top_row(1);
                    cout << CYAN << "_ Invoice date:  " << RESET; 
                    if (temp_edit_invoice.date.year != temp_date.year || 
                        temp_edit_invoice.date.month != temp_date.month  || 
                        temp_edit_invoice.date.day != temp_date.day) {
                            temp_date.show_info(1, 0);
                            cout << " => ";
                    }
                    temp_edit_invoice.date.show_info(1, 0);
                    cout << endl;
                }
                if (use_current_date) return_date(temp_edit_invoice.date, 1, 1, 1, 1);
            }

            // edit invoice items
            char select;
            vector<Product> temp_vec = temp_edit_invoice.invoice_vec;
            while (true) {
                cout << endl << "Select an option: " << endl;
                cout << "  + Add item" << endl;
                cout << "  - Delete item" << endl;
                cout << "  / Edit item" << endl;
                cout << "  * Save changes and continue" << endl;
                cout << "  0. Back to main menu" << endl;
                select = _getch();

                if (select == '+' || select == '1' || select == 'a' || select == 'A') {
                    if (!temp_edit_invoice.invoice_type) {
                        Product p_temp;
                        string category, name, serial;
                        unsigned long price;
                        int qua;
                        clear_top_row(0);
                        clear_top_row(4);
                        cout << "Product category: "; 
                        getline(cin, category);
                        cout << "Product name: ";
                        getline(cin, name);
                        cout << "Product serial: ";
                        getline(cin, serial);
                        while (true) {
                            cout << "Product price: ";
                            cin >> price;
                            if (cin.fail()) {
                                clear_top_row(0);
                                cout << "Invalid input, please enter number";
                                Sleep(2000);
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else if (price < 0) {
                                clear_top_row(0);
                                cout << "Invalid number";
                                Sleep(2000);
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else break;
                        }
                        while (true) {
                            cout << "Quantity: ";
                            cin >> qua;
                            if (cin.fail()) {
                                clear_top_row(0);
                                cout << "Invalid input, please enter number";
                                Sleep(2000);
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else if (qua < 1) {
                                clear_top_row(0); 
                                cout << "Invalid number";
                                Sleep(2000);
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else {
                                int index = -1;
                                for (int i = 0; i < temp_vec.size(); i++) {
                                    if (temp_vec[i].category == category && temp_vec[i].name == name && temp_vec[i].serial == serial) {
                                        index = i;
                                        break;
                                    }
                                }

                                if (index > -1) {
                                    temp_vec[index].quantity += qua;
                                }
                                else {                                
                                    p_temp.category = category;
                                    p_temp.name = name;
                                    p_temp.serial = serial;
                                    p_temp.buy_price = price;
                                    p_temp.quantity = qua;
                                    
                                    temp_vec.push_back(p_temp);
                                }
                                break;
                            }
                        }
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }

                    if (temp_edit_invoice.invoice_type) {
                        string name;
                        bool found = 0;
                        unsigned long price;
                        cout << "Product name: ";
                        getline(cin, name);
                        
                        // find and show
                        vector<int> in_vec;
                        if (search_by_name_product(product_vec, name, in_vec)) {
                            found = 1;
                            for (int i = 0; i < in_vec.size(); i++) {
                                if (i < 10) cout << "  "; else cout << " ";
                                cout << i + 1 << ". "; product_vec[in_vec[i]].show_mini_sell();
                            }
                        }
                        else {
                            cout << "Not found";
                            Sleep(2000);
                            cout << endl << endl;
                        }

                        if (found) {
                            // get
                            cout << endl << "Which product would you like to add? ";
                            int number;
                            while (true) {
                                cin >> number;
                                if (cin.fail()) {
                                    clear_top_row(0);
                                    cout << "Invalid input, please enter number";
                                    Sleep(2000);
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else if (number > in_vec.size() || number < 1) {
                                    clear_top_row(0); 
                                    cout << "Invalid number";
                                    Sleep(2000);
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else break;
                            }
                            --number;

                            // price
                            while (true) {
                                cout << "Product price: ";
                                cin >> price;
                                if (cin.fail()) {
                                    clear_top_row(0);
                                    cout << "Invalid input, please enter number";
                                    Sleep(2000);
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else if (price < 0) {
                                    clear_top_row(0);
                                    cout << "Invalid number";
                                    Sleep(2000);
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else break;
                            }

                            // quantity
                            cout << "Quantity to sell: ";
                            int q;
                            while (true) {
                                cin >> q;
                                if (cin.fail()) {
                                    clear_top_row(0);
                                    cout << "Invalid input, please enter number";
                                    Sleep(2000);
                                    cin.clear();
                                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else if (q < 1) {
                                    clear_top_row(0); 
                                    cout << "Invalid number";
                                    Sleep(2000);
                                    clear_top_row(0);
                                    clear_top_row(1);
                                }
                                else {
                                    int index = -1;
                                    for (int i = 0; i < temp_vec.size(); i++) {
                                        if (temp_vec[i] == product_vec[in_vec[number]] && temp_vec[i].sell_price == price) {
                                            index = i;
                                            break;
                                        }
                                    } 
                                    
                                    if (index > -1) {
                                        if (temp_vec[index].quantity + q <= product_vec[in_vec[number]].quantity) {
                                            temp_vec[index].quantity += q;
                                            break;
                                        }
                                        else {
                                            clear_top_row(0); 
                                            cout << "Invalid number. Max available: " << product_vec[in_vec[number]].quantity - temp_vec[index].quantity;
                                            Sleep(2000);
                                            clear_top_row(0);
                                            clear_top_row(1);
                                        }
                                    }
                                    
                                    else {
                                        if (q <= product_vec[in_vec[number]].quantity) {
                                            temp_vec.push_back(product_vec[in_vec[number]]);
                                            temp_vec[temp_vec.size() - 1].quantity = q;
                                            temp_vec[temp_vec.size() - 1].sell_price = price;
                                            break;
                                        }
                                        else {
                                            clear_top_row(0); 
                                            cout << "Invalid number. Max available: " << product_vec[in_vec[number]].quantity;
                                            Sleep(2000);
                                            clear_top_row(0);
                                            clear_top_row(1);
                                        }
                                    }
                                }
                            }
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                    }
                }
                
                else if (select == '-'  || select == '2' || select == 'd' || select == 'D') {
                    for (int i = 0; i < temp_vec.size(); i++){
                        if (i < 10) cout << "  "; else cout << " ";
                        cout << i + 1 << ". ";
                        temp_vec[i].show_mini(temp_edit_invoice.invoice_type, 1);                        
                    }

                    cout << endl << "Which product would you like to delete? ";
                    int number;
                    while (true) {
                        cin >> number;
                        if (cin.fail()) {
                            clear_top_row(0);
                            cout << "Invalid input, please enter number";
                            Sleep(2000);
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            clear_top_row(0);
                            clear_top_row(1);
                        }
                        else if (number > temp_vec.size() || number < 1) {
                            clear_top_row(0); 
                            cout << "Invalid number";
                            Sleep(2000);
                            clear_top_row(0);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    --number;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "This is the product you selected: " << endl;
                    temp_vec[number].show_mini(temp_edit_invoice.invoice_type, 1);
                    char answer;
                    while (true) {
                        cout << "Are you sure you want to delete it?";
                        answer = _getch();
                        if (answer == 'y' || answer == 'Y' || answer == '1') {
                            temp_vec.erase(temp_vec.begin() + number);
                            break;
                        }
                        else if (answer == '0' || answer == 'n' || answer == 'N') break;
                        else {
                            clear_top_row(0);
                            cout << "Invalid answer";
                            Sleep(2000);
                            clear_top_row(0);
                        }
                    }
                }
                
                else if (select == '/' || select == '3' || select == 'e' || select == 'E') {
                    cout << endl;
                    // show
                    for (int i = 0; i < temp_vec.size(); i++){
                        if (i < 10) cout << "  "; else cout << " ";
                        cout << i + 1 << ". ";
                        temp_vec[i].show_mini(temp_edit_invoice.invoice_type, 1);                        
                    }
                    
                    // get
                    cout << endl << "Which product would you like to edit? ";
                    int num;
                    while (true) {
                        cin >> num;
                        if (cin.fail()) {
                            clear_top_row(0);
                            cout << "Invalid input, please enter number";
                            Sleep(2000);
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            clear_top_row(0);
                            clear_top_row(1);
                        }
                        else if (num > temp_vec.size() || num < 1) {
                            clear_top_row(0); 
                            cout << "Invalid number";
                            Sleep(2000);
                            clear_top_row(0);
                            clear_top_row(1);
                        }
                        else break;
                    }
                    --num;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // edit
                    string category, name, price_str, qua;
                    clear_top_row(0);
                    clear_top_row(4);
                    cout << "Current product category: " << temp_vec[num].category << endl;
                    cout << "New product category: "; getline(cin, category);
                    if (!category.empty()) temp_vec[num].category = category;
                    cout << endl << endl;
                    
                    cout << "Current product name: " << temp_vec[num].name << endl;
                    cout << "New product name: "; getline(cin, name);
                    if (!name.empty()) temp_vec[num].name = name;
                    cout << endl << endl;

                    cout << "Current product price: ";
                    if (temp_edit_invoice.invoice_type) cout << temp_vec[num].sell_price;
                    else cout << temp_vec[num].buy_price; cout << endl;
                    while (true) {
                        cout << "New product price: ";
                        getline(cin, price_str);
                        if (price_str.empty()) break;
                        else if (!is_number(price_str)) {
                            clear_top_row(0);
                            cout << "Invalid input, please enter number";
                            Sleep(2000);
                            clear_top_row(0);
                        }
                        else {
                            if (temp_edit_invoice.invoice_type) 
                                temp_vec[num].sell_price = stoul(price_str);
                            else temp_vec[num].buy_price = stoul(price_str);
                            break;
                        }
                    }

                    if (!temp_edit_invoice.invoice_type) {
                        while (true) {
                            cout << "New product quantity: ";
                            getline(cin, qua);
                            if (qua.empty()) break;
                            else if (!is_number(qua)) {
                                clear_top_row(0);
                                cout << "Invalid input, please enter number";
                                Sleep(2000);
                                clear_top_row(0);
                            }
                            else if (stoi(qua) < 1) {
                                clear_top_row(0); 
                                cout << "Invalid number";
                                Sleep(2000);
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else {temp_vec[num].quantity = stoi(qua); break;}
                        }
                    }

                    if (temp_edit_invoice.invoice_type) {
                        // calculating old stock
                        int old_quantity_in_invoice = 0;
                        for (Product& old_item : product_vec) {
                            if (old_item == temp_vec[num] && old_item.buy_price == temp_vec[num].buy_price) {
                                old_quantity_in_invoice = old_item.quantity;
                                break;
                            }
                        }
                        int available = temp_vec[num].quantity + old_quantity_in_invoice;
                        
                        cout << "Available stock: " << available << endl;
                        while (true) {
                            cout << "New product quantity: ";
                            getline(cin, qua);
                            if (qua.empty()) break;
                            else if (!is_number(qua)) {
                                clear_top_row(0);
                                cout << "Invalid input, please enter number";
                                Sleep(2000);
                                clear_top_row(0);
                            }
                            else if (stoi(qua) > available) {
                                clear_top_row(0); 
                                cout << "Invalid number. Max available: " << available;
                                clear_top_row(0);
                            }
                            else if (stoi(qua) < 1) {
                                clear_top_row(0); 
                                cout << "Invalid number";
                                Sleep(2000);
                                clear_top_row(0);
                                clear_top_row(1);
                            }
                            else {temp_vec[num].quantity = stoi(qua); break;}
                        }
                    }
                }
                
                else if (select == '*' || select == '4' || select == 's' || select == 'S') {
                    temp_edit_invoice.invoice_vec = temp_vec;
                    clear_top_row(0);
                    clear_top_row(6);
                    cout << "Saved" << endl << endl;
                    break;
                }
                
                else if (select == '0' || select == 'b' || select == 'B') {
                    back = 1;
                    clear_top_row(0);
                    clear_top_row(6);
                    break;
                }
            } 

            // money
            if (!back) {
                string paid;
                cout << "Current amount paid: " << temp_edit_invoice.paid << endl;
                while (true) {
                    cout << "New amount Paid: ";
                    getline(cin, paid);
                    if (paid.empty()) break;
                    else if (!is_number(paid)) {
                        clear_top_row(0);
                        cout << "Invalid input, please enter number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else if (stoul(paid) < 0) {
                        clear_top_row(0);
                        cout << "Invalid number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else {
                        temp_edit_invoice.total = temp_edit_invoice.sum_cal();
                        temp_edit_invoice.paid = stoul(paid);
                        if (temp_edit_invoice.total > temp_edit_invoice.paid)
                            temp_edit_invoice.due = temp_edit_invoice.total - temp_edit_invoice.paid;
                        else temp_edit_invoice.due = 0; 
                        break;
                    }
                }
            }
            
            bool save;
            char save_char;
            while (true) {
                cout << "Save your changes?";
                save_char = _getch();
                if (save_char == 'Y' || save_char == 'y' || save_char == '1') {
                    save = 1;
                    break;
                }
                else if (save_char == 'N' || save_char == 'n' || save_char == '0') {
                    save = 0;
                    break;
                }
                else {
                    clear_top_row(0);
                    cout << "Invalid answer";
                    Sleep(2000);
                    clear_top_row(0);
                }
            }

            // update inventory
            if (save) {
                // return to previous inventory
                Invoice& old_invoice = vec[temp_vec_in[number]];
                if (!old_invoice.invoice_type) {
                    for (Product& old_item : old_invoice.invoice_vec) {
                        for (Product& stock_item : product_vec) {
                            if (stock_item == old_item && stock_item.buy_price == old_item.buy_price) {
                                stock_item.quantity -= old_item.quantity;
                                break;
                            }
                        }
                    }
                } else {
                    for (Product& old_item : old_invoice.invoice_vec) {
                        for (Product& stock_item : product_vec) {
                            if (stock_item == old_item && stock_item.buy_price == old_item.buy_price) {
                                stock_item.quantity += old_item.quantity;
                                break;
                            }
                        }
                    }
                }

                vec[temp_vec_in[number]] = temp_edit_invoice;
                
                // update
                if (!temp_edit_invoice.invoice_type) {
                    for (Product& new_item : temp_edit_invoice.invoice_vec) {
                        bool found = 0;
                        for (Product& stock_item : product_vec) {
                            if (stock_item == new_item && stock_item.buy_price == new_item.buy_price) {
                                stock_item.quantity += new_item.quantity;
                                found = 1;
                                break;
                            }
                        }
                        if (!found) product_vec.push_back(new_item);
                    }
                } else {
                    for (Product& new_item : temp_edit_invoice.invoice_vec) {
                        for (Product& stock_item : product_vec) {
                            if (stock_item == new_item && stock_item.buy_price == new_item.buy_price) {
                                stock_item.quantity -= new_item.quantity;
                                break;
                            }
                        }
                    }
                }
            }   
        }
        
        else {
            cout << YELLOW << "Please choose a valid option" << RESET;
            Sleep(2000);
            clear_top_row(5);
        }
    }
}


void delete_invoice(vector<Invoice>& vec, vector<Product>& product_vec) {    
    char by;
    bool run = 0;
    vector<int> temp_vec_in;
    while (true) {
        cout << "Delete Invoice" << endl << endl;
        cout << "Search by: " << endl;
        cout << "  1. Name" << endl;
        cout << "  2. Id" << endl;
        cout << "  3. Date" << endl;
        cout << "  0. Back to main menu" << endl;
        
        run = 0;
        temp_vec_in.clear();
        by = _getch();

        if (by == '1' || by == 'n' || by == 'N') {
            run = 1;
            string name;
            clear_top_row(0);
            clear_top_row(5);
            cout << "Search by: Name" << endl << endl;
            cout << "Name: ";
            getline(cin, name);
            clear_top_row(0);
            cout << "Result for " << name << ":" << endl << endl;
            
            if (search_by_name_invoice(vec, name, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }
        
        else if (by == '2' || by == 'i' || by == 'I') {
            run = 1;
            string id;
            cout << "Search by: Id" << endl << endl;
            cout << "Id: ";
            getline(cin, id);
            cout << "Result for " << id << ":" << endl << endl;
            
            if (search_by_id_invoice(vec, id, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }
        
        else if (by == '3' || by == 'd' || by == 'D') {
            run = 1;
            string year = "0", month = "0", day = "0";
            bool m, d;
            cout << "Search by: Date" << endl << endl;
            
            while (true) {
                cout << "Year: ";
                getline(cin, year);
                if (!is_number(year) || year.empty()) {
                    clear_top_row(0); 
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else if (stoi(year) < 999 || stoi(year) > 9999) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else {year = to_string(stoi(year) - 1900); break;}
            }
            cout << endl;
            while (true) {
                cout << "Month: ";
                getline(cin, month);
                if (month.empty()) {m = 0; break;}
                else if (!is_number(month)) {
                    clear_top_row(0); 
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else if (stoi(month) < 1 || stoi(month) > 12) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else {month = to_string(stoi(month) - 1); m = 1; break;}
            }
            cout << endl;
            if (m) {
                while (true) {
                    cout << "Day: ";
                    getline(cin, day);
                    if (day.empty()) {d = 0; break;}
                    else if (!is_number(day)) {
                        clear_top_row(0); 
                        cout << "Invalid input, please enter number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else if (stoi(day) < 1 || stoi(day) > 31) {
                        clear_top_row(0); 
                        cout << "Invalid number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else {d = 1; break;}
                }
            } else d = 0;
            cout << endl;

            if (search_by_date_invoice(vec, stoi(year), stoi(month), stoi(day), m, d, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }

        else if (by == '0' || by == 'b' || by == 'B') break;

        if (run) {
            cout << endl << "Which invoice would you like to delete? ";
            int number;
            while (true) {
                cin >> number;
                if (cin.fail()) {
                    clear_top_row(0);
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    clear_top_row(0);
                    clear_top_row(1);
                }
                else if (number > temp_vec_in.size() || number < 1) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                    clear_top_row(1);
                }
                else break;
            }
            --number;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            vec[temp_vec_in[number]].show_info();
            cout << endl << endl;
            char del;
            while (true) {
                cout << "Delete this invoice?";
                del = _getch();
                if (del == 'y' || del == 'Y' || del == '1') {
                    char del_items;
                    while (true) {
                        clear_top_row(0); 
                        cout << "Return items too?";
                        del_items = _getch();
                        if (del_items == 'y' || del_items == 'Y' || del_items == '1') {
                            if (!vec[temp_vec_in[number]].invoice_type) {
                                for (Product& invoice_item : vec[temp_vec_in[number]].invoice_vec) {
                                    for (int j = 0; j < product_vec.size(); j++) {
                                        if (product_vec[j] == invoice_item && 
                                            product_vec[j].buy_price == invoice_item.buy_price) {                                        
                                            product_vec[j].quantity -= invoice_item.quantity;
                                            if (product_vec[j].quantity <= 0) product_vec.erase(product_vec.begin() + j);
                                            break;
                                        }
                                    }
                                }
                            } else {
                                for (Product& old_item : vec[temp_vec_in[number]].invoice_vec) {
                                    bool found = false;
                                    for (Product& stock_item : product_vec) {
                                        if (stock_item == old_item && stock_item.buy_price == old_item.buy_price) {
                                            stock_item.quantity += old_item.quantity;
                                            found = true;
                                            break;
                                        }
                                    }
                                    if (!found) product_vec.push_back(old_item);
                                }
                            }
                            cout << "Invoice items deleted";
                            Sleep(2000);
                            goto delete_now;
                        }
                        else if (del_items == 'n' || del_items == 'N' || del_items == '0') {
                            char make_sure;
                            while (true) {
                                cout << "Warning: This will cause inventory mismatch. Continue?";
                                make_sure = _getch();
                                if (make_sure == 'y' || make_sure == 'Y' || make_sure == '1') goto delete_now;
                                else if (make_sure == 'n' || make_sure == 'N' || make_sure == '0') break;
                                else {
                                    clear_top_row(0);
                                    cout << "Invalid answer";
                                    Sleep(2000);
                                    clear_top_row(0);
                                } 
                            }
                        }
                        else {
                            clear_top_row(0);
                            cout << "Invalid answer";
                            Sleep(2000);
                            clear_top_row(0);
                        }
                    }
                    
                    delete_now:
                    vec.erase(vec.begin() + temp_vec_in[number]);
                    cout << endl << "Deleted";
                    Sleep(2000);
                    break;
                }
                
                else if (del == 'n' || del == 'N' || del == '0') break;
                
                else {
                    clear_top_row(0);
                    cout << "Invalid answer";
                    Sleep(2000);
                    clear_top_row(0);
                }
            }
        }

        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }
}


void sort_invoice(vector<Invoice>& vec) {
    char by;
    while (true) {
        cout << "Sort Invoices" << endl << endl;
        cout << "Sort by: ";
        cout << "  1. Name" << endl;
        cout << "  2. Date" << endl;
        cout << "  3. Reverse" << endl;
        cout << "  0. Back to main menu" << endl;
        
        by = _getch();
        if (by == '1' || by == 'n' || by == 'N') {
            sort(vec.begin(), vec.end(), [](const Invoice& a, const Invoice& b) {
                return a.name < b.name;
            });
        }

        else if (by == '2' || by == 'd' || by == 'D') {
            sort(vec.begin(), vec.end(), [](const Invoice& a, const Invoice& b) {
                if (a.date.year != b.date.year) return a.date.year < b.date.year;
                if (a.date.month != b.date.month) return a.date.month < b.date.month;
                if (a.date.day != b.date.day) return a.date.day < b.date.day;
                if (a.date.hour != b.date.hour) return a.date.hour < b.date.hour;
                if (a.date.min != b.date.min) return a.date.min < b.date.min;
                return a.date.sec < b.date.sec;
            });
        }

        else if (by == '3' || by == 'r' || by == 'R') {
            reverse(vec.begin(), vec.end());
        }

        else if (by == '0' || by == 'b' || by == 'B') break;

        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }
}


void search_invoice(vector<Invoice>& vec) { 
    char by;
    bool run = 0;
    vector<int> temp_vec_in;
    while (true) {
        cout << "Search Invoice" << endl << endl;
        cout << "Search by: " << endl;
        cout << "  1. Name" << endl;
        cout << "  2. Id" << endl;
        cout << "  3. Date" << endl;
        cout << "  0. Back to main menu" << endl;
        
        run = 0;
        temp_vec_in.clear();
        by = _getch();

        if (by == '1' || by == 'n' || by == 'N') {
            run = 1;
            string name;
            clear_top_row(0);
            clear_top_row(5);
            cout << "Search by: Name" << endl << endl;
            cout << "Name: ";
            getline(cin, name);
            clear_top_row(0);
            cout << "Result for " << name << ":" << endl << endl;
            
            if (search_by_name_invoice(vec, name, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }
        
        else if (by == '2' || by == 'i' || by == 'I') {
            run = 1;
            string id;
            cout << "Search by: Id" << endl << endl;
            cout << "Id: ";
            getline(cin, id);
            cout << "Result for " << id << ":" << endl << endl;
            
            if (search_by_id_invoice(vec, id, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }
        
        else if (by == '3' || by == 'd' || by == 'D') {
            run = 1;
            string year = "0", month = "0", day = "0";
            bool m, d;
            cout << "Search by: Date" << endl << endl;
            
            while (true) {
                cout << "Year: ";
                getline(cin, year);
                if (!is_number(year) || year.empty()) {
                    clear_top_row(0); 
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else if (stoi(year) < 999 || stoi(year) > 9999) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else {year = to_string(stoi(year) - 1900); break;}
            }
            cout << endl;
            while (true) {
                cout << "Month: ";
                getline(cin, month);
                if (month.empty()) {m = 0; break;}
                else if (!is_number(month)) {
                    clear_top_row(0); 
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else if (stoi(month) < 1 || stoi(month) > 12) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                }
                else {month = to_string(stoi(month) - 1); m = 1; break;}
            }
            cout << endl;
            if (m) {
                while (true) {
                    cout << "Day: ";
                    getline(cin, day);
                    if (day.empty()) {d = 0; break;}
                    else if (!is_number(day)) {
                        clear_top_row(0); 
                        cout << "Invalid input, please enter number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else if (stoi(day) < 1 || stoi(day) > 31) {
                        clear_top_row(0); 
                        cout << "Invalid number";
                        Sleep(2000);
                        clear_top_row(0);
                    }
                    else {d = 1; break;}
                }
            } else d = 0;
            cout << endl;

            if (search_by_date_invoice(vec, stoi(year), stoi(month), stoi(day), m, d, temp_vec_in)) {
                for (int i = 0; i < temp_vec_in.size(); i++) {
                    if (i < 10) cout << "  "; else cout << " ";
                    cout << i + 1 << ". "; vec[temp_vec_in[i]].mini_show();
                }
            }
            else {
                cout << "Not found";
                Sleep(2000);
                cout << endl << endl;
            }
        }

        else if (by == '0' || by == 'b' || by == 'B') break;

        if (run) {
            cout << endl << "Which invoice's details would you like to view? ";
            int number;
            while (true) {
                cin >> number;
                if (cin.fail()) {
                    clear_top_row(0);
                    cout << "Invalid input, please enter number";
                    Sleep(2000);
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    clear_top_row(0);
                    clear_top_row(1);
                }
                else if (number > temp_vec_in.size() || number < 1) {
                    clear_top_row(0); 
                    cout << "Invalid number";
                    Sleep(2000);
                    clear_top_row(0);
                    clear_top_row(1);
                }
                else break;
            }
            --number;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            vec[temp_vec_in[number]].show_info();

            cout << endl << endl << "Press any key to return to the menu";
            char get_back = _getch();
            break;
        }

        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }
}


void show_invoices(vector<Invoice>& vec) {
    char show;
    while (true) {
        show = _getch();
        cout << "Show all invoices? ";

        if (show == 'y' || show == 'Y' || show == '1') {
            cout << "Yes" << endl << endl;
            for (Invoice& i : vec) i.show_info();
        }

        if (show == 'n' || show == 'N' || show == '0') break;

        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }
}


// ---------------------------------- PRODUCTS ----------------------------------

void buy_product(vector<Product>& product_vec) {
    Invoice temp;
    bool back = 0;
    bool use_current_date;
    cout << "Buy Product" << endl;
    cout << "Please enter the required information" << endl << endl;

    temp.invoice_type = 0;
    
    // name
    cout << "Supplier name: ";
    getline(cin, temp.name);

    // date
    cout << endl;
    cout << "Date: " << endl;
    char date_choice;
    while (true) {
        cout << "Use today's date? ";
        date_choice = _getch();
        if (date_choice == 'y' || date_choice == 'Y' || date_choice == '1') {
            use_current_date = 1;
            cout << "\033[19G" << "yes" << endl;
            break;
        }
        else if(date_choice == 'n' || date_choice == 'N' || date_choice == '0') {
            use_current_date = 0;
            cout << "\033[19G" << "no" << endl;
            break;
        }
        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }

    if (!use_current_date) {
        int d;
        while (true) {
            cout << "  day: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 1 || d > 31) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            } 
            else {temp.date.day = d; break;}
        }
        while (true) {
            cout << "  month: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 1 || d > 12) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            } 
            else {temp.date.month = d - 1; break;}
        }
        while (true) {
            cout << "  year: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 999 || d > 9999) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            }
            else {temp.date.year = d - 1900; break;}
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return_date(temp.date, 0, 0, 0, 1);
    }
    if (use_current_date) return_date(temp.date, 1, 1, 1, 1);
    temp.id = temp.id_generator();

    // item
    Product p_temp;
    string category, name, serial;
    unsigned long price;
    int qua;
    cout << "Product category: "; 
    getline(cin, category);
    cout << "Product name: ";
    getline(cin, name);
    cout << "Product serial: ";
    getline(cin, serial);
    while (true) {
        cout << "Product price: ";
        cin >> price;
        if (cin.fail()) {
            clear_top_row(0);
            cout << "Invalid input, please enter number";
            Sleep(2000);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            clear_top_row(0);
            clear_top_row(1);
        }
        else if (price < 0) {
            clear_top_row(0);
            cout << "Invalid number";
            Sleep(2000);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            clear_top_row(0);
            clear_top_row(1);
        }
        else break;
    }
    while (true) {
        cout << "Quantity: ";
        cin >> qua;
        if (cin.fail()) {
            clear_top_row(0);
            cout << "Invalid input, please enter number";
            Sleep(2000);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            clear_top_row(0);
            clear_top_row(1);
        }

        else if (qua < 1) {
            clear_top_row(0); 
            cout << "Invalid number";
            Sleep(2000);
            clear_top_row(0);
            clear_top_row(1);
        }
        
        else {                                 
            p_temp.category = category;
            p_temp.name = name;
            p_temp.serial = serial;
            p_temp.buy_price = price;
            p_temp.quantity = qua;
            
            temp.invoice_vec.push_back(p_temp);
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // push to vector
    bool found = 0;
    for (Product& stock_item : product_vec) {
        if (stock_item == temp.invoice_vec[0] && stock_item.buy_price == temp.invoice_vec[0].buy_price) {
            stock_item.quantity += temp.invoice_vec[0].quantity;
            found = 1;
            break;
        }
    }
    if (!found) product_vec.push_back(temp.invoice_vec[0]);
}


void sell_product(vector<Product>& product_vec) {
    Invoice temp;
    bool back = 0;
    bool use_current_date;
    cout << "Sell Product" << endl;
    cout << "Please enter the required information" << endl << endl;

    temp.invoice_type = 1;
    
    // name
    cout << "Customer name: ";
    getline(cin, temp.name);

    // date
    cout << endl;
    cout << "Date: " << endl;
    char date_choice;
    while (true) {
        cout << "Use today's date? ";
        date_choice = _getch();
        if (date_choice == 'y' || date_choice == 'Y' || date_choice == '1') {
            use_current_date = 1;
            cout << "\033[19G" << "yes" << endl;
            break;
        }
        else if(date_choice == 'n' || date_choice == 'N' || date_choice == '0') {
            use_current_date = 0;
            cout << "\033[19G" << "no" << endl;
            break;
        }
        else {
            clear_top_row(0);
            cout << "Please choose a valid option";
            Sleep(2000);
            clear_top_row(0);
        }
    }

    if (!use_current_date) {
        int d;
        while (true) {
            cout << "  day: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 1 || d > 31) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            } 
            else {temp.date.day = d; break;}
        }
        while (true) {
            cout << "  month: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 1 || d > 12) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            } 
            else {temp.date.month = d - 1; break;}
        }
        while (true) {
            cout << "  year: ";
            cin >> d;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (d < 999 || d > 9999) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            }
            else {temp.date.year = d - 1900; break;}
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return_date(temp.date, 0, 0, 0, 1);
    }
    if (use_current_date) return_date(temp.date, 1, 1, 1, 1);
    temp.id = temp.id_generator();

    // ---- item ----
    string name;
    bool found = 0;
    unsigned long price;
    cout << "Product name: ";
    getline(cin, name);
    
    // find and show
    vector<int> in_vec;
    if (search_by_name_product(product_vec, name, in_vec)) {
        found = 1;
        for (int i = 0; i < in_vec.size(); i++) {
            if (i < 10) cout << "  "; else cout << " ";
            cout << i + 1 << ". "; product_vec[in_vec[i]].show_mini_sell();
        }
    }
    else {
        cout << "Not found";
        Sleep(2000);
        cout << endl << endl;
    }

    if (found) {  
        // get
        cout << endl << "Which product would you like to sell? ";
        int number;
        while (true) {
            cin >> number;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (number > in_vec.size() || number < 1) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            }
            else break;
        }
        --number;

        // price
        while (true) {
            cout << "Product price: ";
            cin >> price;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else if (price < 0) {
                clear_top_row(0);
                cout << "Invalid number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            else break;
        }

        // quantity
        int q;
        while (true) {
            cout << "Quantity to sell: ";
            cin >> q;
            if (cin.fail()) {
                clear_top_row(0);
                cout << "Invalid input, please enter number";
                Sleep(2000);
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                clear_top_row(0);
                clear_top_row(1);
            }
            
            else if (q < 1) {
                clear_top_row(0); 
                cout << "Invalid number";
                Sleep(2000);
                clear_top_row(0);
                clear_top_row(1);
            }
            
            else {     
                while (true) {
                    if (q <= product_vec[in_vec[number]].quantity) {
                        temp.invoice_vec.push_back(product_vec[in_vec[number]]);
                        temp.invoice_vec[0].quantity = q;
                        temp.invoice_vec[0].sell_price = price;
                        break;
                    }
                    else {
                        clear_top_row(0); 
                        cout << "Invalid number. Max available: " << product_vec[in_vec[number]].quantity;
                        Sleep(2000);
                        clear_top_row(0);
                        clear_top_row(1);
                    }
                }
            }
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }    
}


void edit_product(vector<Product>& product_vec) {
    cout << "Edit product" << endl;

}


// bool calendar (gregorian or jalali)
// fix date and convert to jalali
// find something better for invoice show info
// check messages (error messages)
// check clean messages
// auto save option
// serach by id or som else for selling product
// middle write for titels
int main() {
    vector<Invoice> vec;
    Product p, p2, p3, p4;
    bool idk = 1;
    p.category = "cat";
    p.name = "name";
    p.serial = "ser";
    p.buy_price = 12300;

    p2.category = "CAT2";
    p2.name = "name2";
    p2.serial = "serial2";
    p2.buy_price = 1313100;
    
    p3.category = "CAT2";
    p3.name = "name2";
    p3.serial = "serial2";
    p3.buy_price = 1313100;
    
    p4.category = "CAT2";
    p4.name = "name2";
    p4.serial = "serial2";
    p4.buy_price = 1313100;

    vector<Product> product_vec = {p, p2, p3, p4};
    create_invoice(vec, product_vec);
    vec[0].show_info();
    cin.get();
    Invoice i;
    i.name = "invoice name";
    i.date.day = 1;
    i.date.month = 1;
    i.date.year = 126;
    i.date.sec = 1;
    i.date.min = 1;
    i.date.hour = 1;
    i.id = "1111";
    vec.push_back(i);

    // edit_invoice(vec, product_vec);
    cout << "hi";
}
