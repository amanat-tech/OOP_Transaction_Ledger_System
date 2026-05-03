#include<iostream>    //input,output
#include<vector>      //dynamic array for storing transaction
#include<fstream>     //file handling
#include<cmath>       //floor() function for commision
#include<regex>       //phone number validation  , Regular Expression
using namespace std;

//-------------------Base class -----------------
class Transaction
{  protected:
      double amount;
      string  phone;

  //default constructor
  public:
    Transaction(){ 
    amount = 0;
    phone = "03000000000";}

   //parameterized connstructor
   Transaction(double amt, string phn){
    setAmount(amt);
    setPhone(phn);}

   //Only amount is given ,phone set to default
   Transaction(double amt){
    setAmount(amt);
    phone = 03000000000;}


    //Setter for amount with validation
    void setAmount(double amt)
    {
        if(amt<=0){
            cout<<"Invalid amount! Setting default Rs.1";
            amount = 1;}
         else 
         { amount = amt;}
        
    }

    //Setter for phone number with regex validation
    void setPhone(string phn)
    {
     regex pattern("^03[0-9]{9}$");
     //pattern insure Pakistani pattern 03xxxxxxxxx
        if(regex_match(phn, pattern)){
        phone = phn;}
        else{
            cout<<"Invalid Phone Number";
            phone = "03000000000"; //default
        }
    }

    //Pure Virtual Function(force child classes to implement)
    virtual double calculateCommission() = 0;
    virtual string getType() = 0;
    //virtual destructor 
    virtual ~Transaction(){
        ofstream file("audit_log.txt", ios:: app);
        file<<"Transaction destroy | Amount : <<amount<<\n";
        file.close();}
};

//---------------Derived class: Mobile load-------------
class MobileLoad:public Transaction
{
    public:
    //default constructor
    MobileLoad():Transaction(){};
   
    //parameterized constructor 
    MobileLoad(double amt, string phn):Transaction(amt, phn){};

    //constructor
    MobileLoad(double amt):Transaction(amt){};

    //Commission = 2.5%
    double calculateCommission(){
        double comm = floor(amount * 0.025);
        return (comm < 2 )? 2: comm;
    }
    //return type
    string getType(){
        return " Mobile Load ";
    }
};

// ================= DERIVED CLASS: EASYPAISA =================
class EasyPaisa : public Transaction {
    string type; // cash-in or cash-out

public:
    // Default constructor
    EasyPaisa() : Transaction() {
        type = "cash-in";
    }

    // Parameterized constructor
    EasyPaisa(double amt, string ph, string t) : Transaction(amt, ph) {
        type = t;
    }

    // Convenience constructor
    EasyPaisa(double amt) : Transaction(amt) {
        type = "cash-in";
    }

    // Commission rules based on amount slabs
    double calculateCommission() {
        if (amount <= 1000) return 10;
        else if (amount <= 5000) return 25;
        else return 25 + (amount - 5000) * 0.003;
    }

    // Returns type with direction
    string getType() {
        return "EasyPaisa (" + type + ")";
    }
};


// ================= DERIVED CLASS: SIM REPLACEMENT =================
class SIMReplacement : public Transaction {
public:
    SIMReplacement() : Transaction() {}
    SIMReplacement(double amt, string ph) : Transaction(amt, ph) {}
    SIMReplacement(double amt) : Transaction(amt) {}

    // Flat commission
    double calculateCommission() {
        return 150; // Bilal's share
    }

    string getType() {
        return "SIM Replacement";
    }
};


// ================= LEDGER CLASS =================
class DailyLedger {
    vector<Transaction*> transactions; 
    // Stores pointers to different transaction types (polymorphism)

public:
    // Adds transaction to ledger
    void addTransaction(Transaction* t) {
        transactions.push_back(t);
    }

    // Prints all transactions
    void printLedger() {
        cout << "\n--- Daily Transactions ---\n";
        for (auto t : transactions) {
            cout << t->getType()
                 << " | Commission: Rs. "
                 << t->calculateCommission() << endl;
        }
    }

    // Calculates total commission
    double totalCommission() {
        double total = 0;
        for (auto t : transactions) {
            total += t->calculateCommission();
        }
        return total;
    }

    // Writes final receipt to file
    void closeDay() {
        ofstream file("receipt.txt");
        file << "Total Commission: Rs. " << totalCommission();
        file.close();
    }

    // Destructor (memory cleanup)
    ~DailyLedger() {
        for (auto t : transactions) {
            delete t; // calls destructor of each object
        }
    }
};


// ================= MAIN FUNCTION =================
int main() {

    DailyLedger ledger;

    Transaction* t1 = new MobileLoad(); 
    // Default constructor

    Transaction* t2 = new MobileLoad(100, "03012345678"); 
    // Fully parameterized constructor

    Transaction* t3 = new EasyPaisa(6000); 
    // Convenience constructor

    Transaction* t4 = new SIMReplacement(250, "03123456789");

    // Adding transactions to ledger
    ledger.addTransaction(t1);
    ledger.addTransaction(t2);
    ledger.addTransaction(t3);
    ledger.addTransaction(t4);

    // Display transactions
    ledger.printLedger();

    // Show total commission
    cout << "\nTotal Commission: Rs. "
         << ledger.totalCommission() << endl;

    // Save result to file
    ledger.closeDay();

    return 0;
}
