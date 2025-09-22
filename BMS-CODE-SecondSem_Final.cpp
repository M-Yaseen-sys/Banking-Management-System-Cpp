#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <sstream>
#include <ctime>
#include <iomanip>
using namespace std;
//-----------Regex Validations------
bool validateID(int id)
{
    return id >= 1000 && id <= 9999; // Example validation for 4-digit IDs
}
bool validatePhone(const string &phone) // Validation for Phone no
{
    regex pattern("^\\d{11}$");
    return regex_match(phone, pattern);
}
bool validateCNIC(const string &cnic) // Validation for CNIC
{
    regex pattern("^\\d{5}-\\d{7}-\\d$");
    return regex_match(cnic, pattern);
}
bool validateEmail(const string &email) // Validation for Email
{
    regex pattern("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex_match(email, pattern);
}
bool validateDOB(const string &dob) // Validation for Date of Birth
{
    regex pattern("^\\d{4}-\\d{2}-\\d{2}$");
    return regex_match(dob, pattern);
}
bool validateGender(const string &gender) // Validation for Gender
{
    regex pattern("^(?i)(male|female)$");
    return regex_match(gender, pattern);
}
bool validateAccountNumber(int accNo) // Validation for Account Number
{
    return accNo >= 10000 && accNo <= 99999;
}
// bool validateCustomerID(int custID) {
//     if (custID >= 1000 && custID <= 9999) {
//         return true;
//     } else {
//         cout << "Invalid Customer ID format. Please enter a 4-digit integer." << endl;
//         return false;
//     }
// }
bool Check_Unique_ID(int id)
{
    ifstream obj("Customers.txt");
    if (obj.is_open())
    {
        string line;
        while (getline(obj, line))
        {
            int existingid = stoi(line.substr(0, line.find(',')));
            if (existingid == id)
            {
                return false;
            }
        }
    }
    return true;
}
bool Check_Unique_AccountNumber(int accNo)
{
    ifstream obj("Accounts.txt", ios::in);
    if (obj.is_open())
    {
        string line;
        while (getline(obj, line))
        {
            int existingAccNo = stoi(line.substr(0, line.find(',')));
            if (existingAccNo == accNo)
            {
                return false;
            }
        }
    }
    return true;
}
bool Check_Unique_TransactionID(int transID)
{
    ifstream inFile("Transactions.txt");
    if (inFile.is_open())
    {
        string line;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string transID_str;
            getline(ss, transID_str, ',');
            if (stoi(transID_str) == transID)
            {
                inFile.close();
                return false;
            }
        }
        inFile.close();
    }
    return true;
}
bool Check_Unique_LoanID(int loanID)
{
    ifstream inFile("Loans.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        while (getline(inFile, line))
        {
            stringstream ss(line);
            string loanID_str;
            getline(ss, loanID_str, ',');
            int existingLoanID = stoi(loanID_str);
            if (existingLoanID == loanID)
            {
                inFile.close();
                return false; // Not unique
            }
        }
        inFile.close();
    }
    return true; // Unique
}
bool validateCustomerID(int custID)
{
    if (custID >= 1000 && custID <= 9999)
    {
        return true;
    }
    else
    {
        cout << "Invalid Customer ID format. Please enter a 4-digit integer." << endl;
        return false;
    }
}
//-----------------Classes And Functions--------
class Customers
{
private:
    int cust_id;
    string cust_name;
    string cust_address;
    string cust_phoneno;
    string CNIC;
    string cust_email;
    string cust_DOB;
    string cust_gender;
    string cust_occupation;

public:
    Customers(int i, string n, string a, string p, string cnic, string em, string dob, string gender, string occupation)
        : cust_id(i), cust_name(n), cust_address(a), cust_phoneno(p), CNIC(cnic), cust_email(em), cust_DOB(dob), cust_gender(gender), cust_occupation(occupation) {}

    void Save_To_File(ofstream &obj)
    {
        obj << cust_id << "," << cust_name << "," << cust_address << "," << cust_phoneno << "," << CNIC << "," << cust_email << "," << cust_DOB << "," << cust_gender << "," << cust_occupation << " " << endl;
    }

    void display()
    {
        cout << "Customers Information" << endl;
        cout << "Customer ID: " << cust_id << endl;
        cout << "Customer Name: " << cust_name << endl;
        cout << "Customer Address: " << cust_address << endl;
        cout << "Customer Phone Number: " << cust_phoneno << endl;
        cout << "Customer CNIC: " << CNIC << endl;
        cout << "Customer Email: " << cust_email << endl;
        cout << "Customer Date of Birth: " << cust_DOB << endl;
        cout << "Customer Gender: " << cust_gender << endl;
        cout << "Customer Occupation: " << cust_occupation << endl;
    }
};
void Add_Customers()
{
    int id;
    string name, address, phoneno, cnic, email, dob, gender, occupation;

    while (true)
    {
        do
        {
            cout << "Enter Customer ID (4-Digits): ";
            cin >> id;
        } while (!validateID(id));

        if (Check_Unique_ID(id))
        {
            break;
        }
        else
        {
            cout << "Customer Id Already Exist Enter a Unique ID!" << endl;
        }
    }

    cout << "Enter Customer Name : ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Customer Address: ";
    getline(cin, address);

    do
    {
        cout << "Enter Phone Number (11-Digits) : ";
        cin >> phoneno;
    } while (!validatePhone(phoneno));

    do
    {
        cout << "Enter Customer CNIC (12345-1234567-1 format) : ";
        cin >> cnic;
    } while (!validateCNIC(cnic));

    do
    {
        cout << "Enter Customer Email (e.g., example@email.com): ";
        cin >> email;
    } while (!validateEmail(email));

    do
    {
        cout << "Enter Customer Date of Birth (YYYY-MM-DD): ";
        cin >> dob;
    } while (!validateDOB(dob));
    do
    {
        cout << "Enter Customer Gender (Male/Female) : ";
        cin >> gender;
        cin.ignore();
    } while (gender != "Male" && gender != "male" && gender != "Female" && gender != "female");
    cout << "Enter Customer Occupation : ";
    cin >> occupation;
    Customers customer(id, name, address, phoneno, cnic, email, dob, gender, occupation);
    ofstream obj("Customers.txt", ios::app);
    if (obj.is_open())
    {
        customer.Save_To_File(obj);
        cout << "Customer Added Successfully " << endl;
    }
    else
    {
        cout << "File Not Found ! " << endl;
    }
}
void viewCustomer()
{
    int searchId;
    do
    {
        cout << "Enter Customer ID (4-Digits): ";
        cin >> searchId;
    } while (!validateID(searchId));

    ifstream inFile("Customers.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        bool found = false;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string id_str, name, address, phone, cnic, email, dob, gender, occupation;

            getline(ss, id_str, ',');
            int id = stoi(id_str);
            getline(ss, name, ',');
            getline(ss, address, ',');
            getline(ss, phone, ',');
            getline(ss, cnic, ',');
            getline(ss, email, ',');
            getline(ss, dob, ',');
            getline(ss, gender, ',');
            getline(ss, occupation);

            if (searchId == id)
            {
                Customers customer(id, name, address, phone, cnic, email, dob, gender, occupation);
                customer.display();
                found = true;
                break;
            }
        }
        inFile.close();
        if (!found)
        {
            cout << "Customer with ID " << searchId << " not found." << endl;
            string ch;
            cout << "Do you want to become our Customer ? (Yes/No): ";
            cin >> ch;
            if (ch == "Yes" || ch == "yes")
            {
                Add_Customers();
            }
            cout << "Thank you For Visiting ! Have a Great Day.." << endl;
        }
        else
        {
            cerr << "Error opening file for reading." << endl;
        }
    }
}
void View_All_Customers()
{
    ifstream inFile("Customers.txt", ios::in);
    if (inFile.is_open())
    {
        // Check if the file is empty
        inFile.seekg(0, ios::end);
        if (inFile.tellg() == 0)
        {
            cout << "The file is empty. No customers found." << endl;

            inFile.close();
            return;
        }

        inFile.seekg(0, ios::beg); // Reset file pointer to the beginning

        string line;
        cout << "Customers Details :" << endl;
        cout << "------------------------------------------------------------" << endl;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string id, name, address, phoneno, cnic, email, dob, gender, occupation;

            // Read and parse each field from the line
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, address, ',');
            getline(ss, phoneno, ',');
            getline(ss, cnic, ',');
            getline(ss, email, ',');
            getline(ss, dob, ',');
            getline(ss, gender, ',');
            getline(ss, occupation);

            cout << "ID: " << id << endl;
            cout << "Name: " << name << endl;
            cout << "Address: " << address << endl;
            cout << "Phone No: " << phoneno << endl;
            cout << "CNIC: " << cnic << endl;
            cout << "Email: " << email << endl;
            cout << "DOB: " << dob << endl;
            cout << "Gender: " << gender << endl;
            cout << "Occupation: " << occupation << endl;
            cout << "------------------------------------------------------------" << endl;
        }
        inFile.close();
    }
    else
    {
        cerr << "Error opening file for reading." << endl;
    }
}
class Account
{
protected:
    int accNo;
    int custID;
    double balance;
    string acc_type;
    string creation_date;

public:
    Account(int acc, int cust, double bal, string t) : accNo(acc), custID(cust), balance(bal), acc_type(t)
    {
        time_t now = time(0);      // Get current time
        tm *ltm = localtime(&now); // Convert to local time
        // Format date and time as a string
        creation_date = to_string(ltm->tm_mday) + "/" +
                        to_string(1 + ltm->tm_mon) + "/" +
                        to_string(1900 + ltm->tm_year) + " " +
                        to_string(1 + ltm->tm_hour) + ":" +
                        to_string(1 + ltm->tm_min) + ":" +
                        to_string(1 + ltm->tm_sec);
    }
    virtual void Save_To_File(ofstream &obj) = 0; // Pure virtual function
    virtual void Display() = 0;                   // Pure Virtual Function
    int GetAccNo() const
    {
        return accNo;
    }

    double GetBalance() const
    {
        return balance;
    }
};
class SavingAccount : public Account
{
public:
    SavingAccount(int acc, int cust, double bal, string t) : Account(acc, cust, bal, t) {}
    void Save_To_File(ofstream &obj) override
    {
        obj << accNo << "," << custID << "," << balance << "," << acc_type << "," << creation_date << endl;
    }
    void Display() override
    {
        cout << "Account Information : " << endl;
        cout << "Account No : " << accNo << endl;
        cout << "Account Balance : $ " << balance << endl;
        cout << "Account Type : " << acc_type << endl;
        cout << "Account Created : " << creation_date << endl;
        cout << "___________________________" << endl;
    }
};
class CurrentAccount : public Account
{
public:
    CurrentAccount(int acc, int cust, double bal, string t) : Account(acc, cust, bal, t) {}
    void Save_To_File(ofstream &obj) override
    {
        obj << accNo << "," << custID << "," << balance << ",Current" << "," << creation_date << endl;
    }
    void Display()
    {
        cout << "Account Information : " << endl;
        cout << "Account No : " << accNo << endl;
        cout << "Account Balance : $ " << balance << endl;
        cout << "Account Type : " << acc_type << endl;
        cout << "Account Created : " << creation_date << endl;
        cout << "___________________________________" << endl;
    }
};
void Add_Account()
{
    int accNo, custID;
    string type;
    double balance;
    cout << "Welcome To Account Creation Portal" << endl;
    cout << "__________________________________" << endl;
    while (true)
    {
        do
        {
            cout << "Enter Account Number (5-Digits): ";
            cin >> accNo;
        } while (!validateAccountNumber(accNo));

        if (Check_Unique_AccountNumber(accNo))
        {
            break;
        }
        else
        {
            cout << "Account Number Already Exists! Enter a Unique Account Number!" << endl;
        }
    }
    do
    {
        cout << "Enter Customer ID (4-Digits): ";
        cin >> custID;
    } while (!validateID(custID));

    ifstream customerFile("Customers.txt", ios::in);
    bool customerExists = false;

    if (customerFile.is_open())
    {
        string line;
        while (getline(customerFile, line))
        {
            int existingCustID = stoi(line.substr(0, line.find(',')));
            if (existingCustID == custID)
            {
                customerExists = true;
                break;
            }
        }
        customerFile.close();
    }

    if (!customerExists)
    {
        cout << "Customer ID does not exist in our records." << endl;
        cout << "Would you like to become our customer? (yes/no): ";
        string response;
        cin >> response;
        if (response == "yes" || response == "Yes")
        {
            Add_Customers();
            cout << "Please become our customer first to proceed with account creation." << endl;
            return;
        }
        else
        {
            cout << "Account creation cancelled." << endl;
            cout << "_____________________________" << endl;
            return;
        }
    }
    cout << "Enter Account Type (Saving/Current): ";
    cin >> type;
    cout << "Enter Initial Balance: ";
    cin >> balance;

    Account *account;
    if (type == "Saving" || type == "saving")
    {
        account = new SavingAccount(accNo, custID, balance, type);
    }
    else
    {
        account = new CurrentAccount(accNo, custID, balance, type);
    }

    ofstream obj("Accounts.txt", ios::app);
    if (obj.is_open())
    {
        account->Save_To_File(obj);
        cout << "Congrats! Account Created Successfully!" << endl;
        cout << "_________________________________________" << endl;
    }
    else
    {
        cout << "File Not Found!" << endl;
    }
}
void ViewAccount()
{
    int searchAccNo;
    cout << "______________________________________" << endl;
    cout << "Welcome To View Account Via Account No " << endl;
    cout << "Enter Account Number (5-Digits): ";
    cin >> searchAccNo;
    ifstream inFile("Accounts.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        bool found = false;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string accNo_str, custID_str, balance_str, type, date_time;

            // Read and parse each field from the line
            getline(ss, accNo_str, ',');
            int accNo = stoi(accNo_str);
            getline(ss, custID_str, ',');
            int custID = stoi(custID_str);
            getline(ss, balance_str, ',');
            double balance = stod(balance_str);
            getline(ss, type, ',');
            getline(ss, date_time);
            if (searchAccNo == accNo)
            {
                if (type == "Saving")
                {
                    SavingAccount account(accNo, custID, balance, type);
                    account.Display();
                }
                else
                {
                    CurrentAccount account(accNo, custID, balance, type);
                    account.Display();
                }
                found = true;
                break;
            }
        }
        inFile.close();
        if (!found)
        {
            cout << "Account with Account Number " << searchAccNo << " not found." << endl;
            string choice;
            cout << "Do you want to Create Account? (Yes/No): ";
            cin >> choice;
            if (choice == "Yes" || choice == "yes")
            {
                Add_Account();
            }
            else
            {
                cout << "Thanks For Choosing Our Services!" << endl;
                cout << "_________________________________" << endl;
            }
        }
    }
    else
    {
        cout << "Error opening file for reading." << endl;
    }
}
void View_All_Accounts()
{
    ifstream inFile("Accounts.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        cout << "------------------------------------------------------------" << endl;
        cout << "Accounts Details:" << endl;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string accNo_str, custID_str, balance_str, type, creationDate;

            // Read and parse each field from the line
            getline(ss, accNo_str, ',');
            int accNo = stoi(accNo_str);
            getline(ss, custID_str, ',');
            int custID = stoi(custID_str);
            getline(ss, balance_str, ',');
            double balance = stod(balance_str);
            getline(ss, type, ',');
            getline(ss, creationDate);

            // Display account details
            cout << "Account Number: " << accNo << endl;
            cout << "Customer ID: " << custID << endl;
            cout << "Balance: $  " << balance << endl;
            cout << "Account Type: " << type << endl;
            cout << "Creation Date: " << creationDate << endl;
            cout << "------------------------------------------------------------" << endl;
        }
        inFile.close();
    }
    else
    {
        cerr << "Error opening file for reading." << endl;
    }
}
class Transaction               //---------------------
{
private:
    int transID;
    int accNo;
    double amount;
    string type;
    string trans_date;

public:
    Transaction(int tID, int acc, double amt, string t) : transID(tID), accNo(acc), amount(amt), type(t)
    {
        time_t now = time(0);      // Get current time
        tm *ltm = localtime(&now); // Convert to local time
        // Format date and time as a string
        trans_date = to_string(ltm->tm_mday) + "/" +
                     to_string(1 + ltm->tm_mon) + "/" +
                     to_string(1900 + ltm->tm_year) + " " +
                     to_string(1 + ltm->tm_hour) + ":" +
                     to_string(1 + ltm->tm_min) + ":" +
                     to_string(1 + ltm->tm_sec);
    }

    void Save_To_File(ofstream &obj)
    {
        obj << transID << "," << accNo << "," << amount << "," << type << "," << trans_date << endl;
    }

    void Display()
    {
        cout << "Transaction Information: " << endl;
        cout << "Transaction ID: " << transID << endl;
        cout << "Account No: " << accNo << endl;
        cout << "Amount: $ " << amount << endl;
        cout << "Transaction Type: " << type << endl;
        cout << "Transaction Date: " << trans_date << endl;
        cout << "___________________________" << endl;
    }

    int GetTransID() const
    {
        return transID;
    }

    int GetAccNo() const
    {
        return accNo;
    }

    double GetAmount() const
    {
        return amount;
    }

    string GetType() const
    {
        return type;
    }
};
void Perform_Transaction()
{
    int transID, accNo;
    double amount;
    string type;

    cout << "Welcome To Transaction Portal" << endl;
    cout << "__________________________________" << endl;

    while (true)
    {
        do
        {
            cout << "Enter Transaction ID (5-Digits): ";
            cin >> transID;
        } while (!validateAccountNumber(transID));

        if (Check_Unique_TransactionID(transID))
        {
            break;
        }
        else
        {
            cout << "Transaction ID Already Exists! Enter a Unique Transaction ID!" << endl;
        }
    }
    do
    {
        cout << "Enter Account Number (5-Digits): ";
        cin >> accNo;
    } while (!validateAccountNumber(accNo));

    // Check if the account number exists
    ifstream accFile("Accounts.txt", ios::in);
    vector<string> accounts;
    string line;
    bool accountFound = false;

    while (getline(accFile, line))
    {
        istringstream ss(line);
        string accNo_str;
        getline(ss, accNo_str, ',');
        if (stoi(accNo_str) == accNo)
        {
            accountFound = true;
        }
        accounts.push_back(line);
    }
    accFile.close();

    if (!accountFound)
    {
        cout << "Account with number " << accNo << " not found!" << endl;
        return;
    }

    cout << "Enter Transaction Type (Deposit/Withdraw): ";
    cin >> type;
    cout << "Enter Amount: ";
    cin >> amount;

    for (auto &account : accounts)
    {
        istringstream ss(account);
        string accNo_str, custID_str, balance_str, type_str, creationDate;

        getline(ss, accNo_str, ',');
        if (stoi(accNo_str) == accNo)
        {
            getline(ss, custID_str, ',');
            getline(ss, balance_str, ',');
            getline(ss, type_str, ',');
            getline(ss, creationDate);

            double currentBalance = stod(balance_str);
            double newBalance;

            if (type == "Deposit" || type == "deposit")
            {
                newBalance = currentBalance + amount;
            }
            else if (type == "Withdraw" || type == "withdraw")
            {
                if (currentBalance < amount)
                {
                    cout << "Insufficient balance for withdrawal!" << endl;
                    return;
                }
                newBalance = currentBalance - amount;
            }
            else
            {
                cout << "Invalid transaction type!" << endl;
                return;
            }

            account = accNo_str + "," + custID_str + "," + to_string(newBalance) + "," + type_str + "," + creationDate;
            break;
        }
    }
    ofstream accFileOut("Accounts.txt", ios::out);
    for (const auto &account : accounts)
    {
        accFileOut << account << endl;
    }
    accFileOut.close();

    Transaction transaction(transID, accNo, amount, type);
    ofstream transFile("Transactions.txt", ios::app);
    if (transFile.is_open())
    {
        transaction.Save_To_File(transFile);
        cout << "Transaction Successful!" << endl;
        cout << "_________________________________" << endl;
    }
    else
    {
        cout << "File Not Found!" << endl;
    }
}
void View_Transaction_By_ID()
{
    int transID;
    do
    {
        cout << "Enter Transaction ID (4-Digit): ";
        cin >> transID;
    } while (!validateID(transID));

    ifstream inFile("Transactions.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        bool found = false;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string transID_str, accNo_str, amount_str, type, trans_date;

            getline(ss, transID_str, ',');
            if (stoi(transID_str) == transID)
            {
                getline(ss, accNo_str, ',');
                int accNo = stoi(accNo_str);
                getline(ss, amount_str, ',');
                double amount = stod(amount_str);
                getline(ss, type, ',');
                getline(ss, trans_date);

                Transaction transaction(transID, accNo, amount, type);
                transaction.Display();

                found = true;
                break;
            }
        }
        inFile.close();
        if (!found)
        {
            cout << "Transaction with ID " << transID << " not found." << endl;
        }
    }
    else
    {
        cout << "Error opening file for reading." << endl;
    }
}
void View_All_Transactions()
{
    ifstream inFile("Transactions.txt", ios::in);

    if (inFile.is_open())
    {
        // Check if the file is empty
        inFile.seekg(0, ios::end);
        if (inFile.tellg() == 0)
        {
            cout << "No transactions found." << endl;
            cout << "Perform Some Transactions First ! " << endl;
            inFile.close();
            return;
        }
        inFile.seekg(0, ios::beg);
        string line;
        cout << "------------------------------------------------------------" << endl;
        cout << "Transactions Details:" << endl;
        while (getline(inFile, line))
        {
            istringstream ss(line);
            string transID_str, accNo_str, amount_str, type, trans_date;

            getline(ss, transID_str, ',');
            int transID = stoi(transID_str);
            getline(ss, accNo_str, ',');
            int accNo = stoi(accNo_str);
            getline(ss, amount_str, ',');
            double amount = stod(amount_str);
            getline(ss, type, ',');
            getline(ss, trans_date);

            Transaction transaction(transID, accNo, amount, type);
            transaction.Display();
        }
        inFile.close();
    }
    else
    {
        cerr << "Error opening file for reading." << endl;
    }
}
class Loan
{
private:
    int loanID;
    int custID;
    double amount;
    string type;
    double rate;               // Interest rate
    double monthlyInstallment; // Monthly installment amount
    string issueDate;          // Date when loan was issued
    int durationMonths;        // Loan duration in months

public:
    // Constructor
    Loan(int id, int cust, double amt, string t, double r, double installment, string date, int duration)
        : loanID(id), custID(cust), amount(amt), type(t), rate(r), monthlyInstallment(installment), issueDate(date), durationMonths(duration) {}

    // Save loan details to file
    void Save_To_File(ofstream &file) const
    {
        file << loanID << "," << custID << "," << amount << "," << type << "," << rate << "," << monthlyInstallment << "," << issueDate << "," << durationMonths << endl;
    }

    // Display loan details
    void Display() const
    {
        cout << "Loan ID: " << loanID << endl;
        cout << "Customer ID: " << custID << endl;
        cout << "Loan Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "Loan Type: " << type << endl;
        cout << "Interest Rate: " << rate << "%" << endl;
        cout << "Monthly Installment: $" << fixed << setprecision(2) << monthlyInstallment << endl;
        cout << "Issue Date: " << issueDate << endl;
        cout << "Loan Duration: " << durationMonths << " months" << endl;
        cout << "------------------------------------------------------------" << endl;
    }

    // Getter for loan ID
    int GetLoanID() const { return loanID; }
};
void Take_Loan()
{
    int loanID, custID, duration;
    double amount, rate;
    string type, issueDate;

    cout << "Welcome To Loan Portal" << endl;
    cout << "__________________________________" << endl;

    do
    {
        cout << "Enter Loan ID (4-Digits): ";
        cin >> loanID;
    } while (!validateID(loanID) && Check_Unique_LoanID(loanID));

    // Validate and get Customer ID
    while (true)
    {
        cout << "Enter Customer ID (4-Digits): ";
        cin >> custID;

        if (validateCustomerID(custID))
        {
            break;
        }
        else
        {
            cout << "Invalid Customer ID format. Please enter a 4-digit integer." << endl;
        }
    }

    // Get loan type, amount, interest rate, issue date, and duration
    do
    {
        cout << "Enter Loan Type (Personal/Business): ";
        cin >> type;
    } while (type != "Personal" && type != "personal" && type != "Business" && type != "business");

    cout << "Enter Loan Amount: $";
    cin >> amount;

    cout << "Enter Interest Rate (%): ";
    cin >> rate;

    // Get current date as issue date
    time_t now = time(0);
    tm *ltm = localtime(&now);
    issueDate = to_string(1900 + ltm->tm_year) + "-" + to_string(1 + ltm->tm_mon) + "-" + to_string(ltm->tm_mday);

    cout << "Enter Loan Duration (in months): ";
    cin >> duration;

    // Calculate monthly installment
    double monthlyInstallment = amount * (rate / 100) / duration;

    // Create Loan object
    Loan loan(loanID, custID, amount, type, rate, monthlyInstallment, issueDate, duration);

    // Save Loan to file
    ofstream loanFile("Loans.txt", ios::app);
    if (loanFile.is_open())
    {
        loan.Save_To_File(loanFile);
        loanFile.close();
        cout << "Loan Taken Successfully!" << endl;
        cout << "_________________________________" << endl;
    }
    else
    {
        cout << "Error opening file for saving." << endl;
    }
}
void View_Loan_By_ID()
{
    int searchLoanID;
    cout << "Enter Loan ID (4-Digits): ";
    cin >> searchLoanID;
    // Read from Loans.txt and display loan details
    ifstream inFile("Loans.txt", ios::in);
    if (inFile.is_open())
    {
        string line;
        bool found = false;
        while (getline(inFile, line))
        {
            stringstream ss(line);
            string loanID_str, custID_str, amount_str, type, rate_str, installment_str, issueDate, duration_str;
            if (!getline(ss, loanID_str, ','))
            {
                continue; // Skip empty lines or lines without a loan ID
            }
            int loanID;
            try
            {
                loanID = stoi(loanID_str);
            }
            catch (const std::invalid_argument &e)
            {
                cerr << "Error converting Loan ID to integer: " << e.what() << endl;
                continue; // Skip invalid lines
            }
            if (loanID == searchLoanID)
            {
                getline(ss, custID_str, ',');
                int custID = stoi(custID_str);
                getline(ss, amount_str, ',');
                double amount = stod(amount_str);
                getline(ss, type, ',');
                getline(ss, rate_str, ',');
                double rate = stod(rate_str);
                getline(ss, installment_str, ',');
                double monthlyInstallment = stod(installment_str);
                getline(ss, issueDate, ',');
                getline(ss, duration_str);
                int duration = stoi(duration_str);

                Loan loan(loanID, custID, amount, type, rate, monthlyInstallment, issueDate, duration);
                loan.Display();
                found = true;
                break;
            }
        }
        inFile.close();

        if (!found)
        {
            cout << "Loan with Loan ID " << searchLoanID << " not found." << endl;
        }
    }
    else
    {
        cerr << "Error opening file for reading." << endl;
    }
}
void View_All_Loans()
{
    ifstream inFile("Loans.txt", ios::in);
    if (!inFile)
    {
        cerr << "Error opening file 'Loans.txt' for reading." << endl;
        return;
    }

    // Check if the file is empty
    inFile.seekg(0, ios::end);
    if (inFile.tellg() == 0)
    {
        cout << "No loans found." << endl;
        inFile.close();
        return;
    }
    inFile.seekg(0, ios::beg);

    string line;
    cout << "------------------------------------------------------------" << endl;
    cout << "Loans Details:" << endl;
    while (getline(inFile, line))
    {
        stringstream ss(line);
        string loanID_str, custID_str, amount_str, type, rate_str, installment_str, issueDate, duration_str;

        // Read loan details from stringstream
        getline(ss, loanID_str, ',');
        getline(ss, custID_str, ',');
        getline(ss, amount_str, ',');
        getline(ss, type, ',');
        getline(ss, rate_str, ',');
        getline(ss, installment_str, ',');
        getline(ss, issueDate, ',');
        getline(ss, duration_str);

        // Convert string values to respective data types with error handling
        int loanID, custID, duration;
        double amount, rate, monthlyInstallment;

        try
        {
            loanID = stoi(loanID_str);
            custID = stoi(custID_str);
            amount = stod(amount_str);
            rate = stod(rate_str);
            monthlyInstallment = stod(installment_str);
            duration = stoi(duration_str);
        }
        catch (const std::exception &e)
        {
            cerr << "Error converting data: " << e.what() << endl;
            continue; // Skip to the next line
        }

        // Display loan details
        cout << "Loan ID: " << loanID << endl;
        cout << "Customer ID: " << custID << endl;
        cout << "Loan Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "Loan Type: " << type << endl;
        cout << "Interest Rate: " << rate << "%" << endl;
        cout << "Monthly Installment: $" << fixed << setprecision(2) << monthlyInstallment << endl;
        cout << "Issue Date: " << issueDate << endl;
        cout << "Loan Duration: " << duration << " months" << endl;
        cout << "------------------------------------------------------------" << endl;
    }
    inFile.close();
}
void DisplayOptions()
{
    cout << "\n";
    cout << "_____________________________________________________" << endl;
    cout << "|         WELCOME TO BANK MANAGEMENT SYSTEM         |" << endl;
    cout << "|___________________________________________________|" << endl;
    cout << "|      Please choose from the following options:    |" << endl;
    cout << "|___________________________________________________|" << endl;
    cout << "|            1. Add Customer                        |" << endl;
    cout << "|            2. View Customer via Customer ID       |" << endl;
    cout << "|            3. Create Account                      |" << endl;
    cout << "|            4. View Account Via Account No         |" << endl;
    cout << "|            5. View All Customers                  |" << endl;
    cout << "|            6. View All Accounts                   |" << endl;
    cout << "|            7. Perform Transaction                 |" << endl;
    cout << "|            8. View Tr()ansaction via ID             |" << endl;
    cout << "|            9. View All Transactions               |" << endl;
    cout << "|            10. Take Loan                          |" << endl;
    cout << "|            11. View Loan Via Loan ID              |" << endl;
    cout << "|            12. View All Loan Details              |" << endl;
    cout << "|            13. Exit                               |" << endl;
    cout << "|___________________________________________________|" << endl;
    cout << "| Your Choice: ";
}
int main()
{
    int choice;
    do
    {
        DisplayOptions();
        cin >> choice;
        switch (choice)
        {
        case 1:
            Add_Customers();
            break;
        case 2:
            viewCustomer();
            break;
        case 3:
            Add_Account();
            break;
        case 4:
            ViewAccount();
            break;
        case 5:
            View_All_Customers();
            break;
        case 6:
            View_All_Accounts();
            break;
        case 7:
            Perform_Transaction();
            break;
        case 8:
            View_Transaction_By_ID();
            break;
        case 9:
            View_All_Transactions();
            break;
        case 10:
            Take_Loan();
            break;
        case 11:
            View_Loan_By_ID();
            break;
        case 12:
            View_All_Loans();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 13);

    return 0;
}
