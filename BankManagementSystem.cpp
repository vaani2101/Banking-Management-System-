#include <iostream>
#include<string>
#include<vector>
#include<iomanip>
using namespace std;
//utility function to clear the clearScreen
void clearScreen(){ cout<<string(1, '\n');}

//base class : User
class User{
 protected:
    string username;
    string password;
public: 
    User(string uname, string pwd ) : username(uname), password(pwd) {}
    bool authenticate(string uname, string pwd ) const {return (username == uname && password == pwd);}
    
}  ;

//derived class: Admin
class Admin: public User {
    public:
        Admin(string uname , string pwd) : User(uname , pwd ){}
        void displayAdminOptions() const{
            cout<<"\n [ Welcome to Admin Menu]\n"<<"1.Add Customer\n" << "2. View All Customer\n" << "3. Exit Admin Menu\n";
        }
};

//Customer class
class Customer {
private:
    string name;
    string accountNumber;
    double balance;
    vector<pair<string , double >> fixedDeposits;
    string goldDepositDetails;
    string documentSafeDetails;

public:
   Customer(string CustName ,  string accNumber, double initialBalance)
        :name(CustName), accountNumber(accNumber), balance(initialBalance) {}
    string getAccountNumber() const {return accountNumber;}
    string getName() const {return name; }
    double getBalance() const {return balance; }
    
    void deposit(double amount){
        balance+= amount;
        cout<<"Deposit Sucessful ! Current balance : ₹ " <<fixed <<setprecision(2)<<balance<<endl;
    }
    bool withdraw(double amount){
        if(amount > balance){
            cout<<"Insufficent balance! "<<endl;
            return false;
        }
        balance-=amount;
        cout<<"withdrawal Sucessful ! Current balance : ₹ " <<fixed <<setprecision(2)<<balance<<endl;
        return true;
    }
    
    void createFD (string fdName , double amount){
        if(amount > balance){
            cout<<"Insufficent balance to create FD! "<<endl;
            return;
        }
        fixedDeposits.push_back({fdName , amount});
        balance-= amount;
         cout<<"FD Sucessful created for  !  : ₹ " <<fixed <<setprecision(2)<<amount<< ". Remaing balance : ₹"<< fixed<<setprecision(2)<<balance<<endl;
    }
    
    void viewFDs() const {
        if(fixedDeposits.empty()){
            cout<<"No FD Available. "<<endl;
            return;
        }
        cout<<"Fixed Deposits: \n";
        for(const auto &fd : fixedDeposits){
            cout<<"- "<<fd.first<< " : ₹ "<<fixed<<setprecision(2) <<fd.second<<endl;
        }
    }
    void depositGold(string details){
        goldDepositDetails = details;
        cout<<"Gold deposit registered Sucessfully !" <<endl;
    }
    void viewGoldDeposits() const {
        if(goldDepositDetails.empty()){
            cout<<"No gold deposits Found !"<<endl;
            return ;
        }
        cout<< "Gold deposit Details:  "<<goldDepositDetails<<endl;
    }
    void depositDocument(string details){
        documentSafeDetails = details;
        cout<<"legal documents registered Sucessfully !" <<endl;
    }
    void viewDocumentDeposits () const {
        if(documentSafeDetails.empty()){
        cout<<"No legal documents Found !"<<endl;
        }
        cout<<"Legal Document details : "<<documentSafeDetails<<endl;
    }
    void displayCustomerOptions() const {
        cout<<"\n [welcome to the Customer Menu]\n" << "1.Deposit Money \n" << "2 withdraw Money\n" <<"3. Check balance \n"
        <<"4. Create Fixed Deposit(FD)\n" << "5. View Fixed Deposit \n" << "6. Deposit Gold\n" << " 7. View Gold Deposits \n" << "8. Deposits legal Document\n"
        <<"9 . View legal Documents\n"<<"10. Exit Customer Menu \n ";
    }
};

//global Storage for Customer
vector<Customer> customers;

//function to find a customer by accountNumber
Customer* findCustomer( string accountNumber){
    for(auto &customer : customers){
        if(customer.getAccountNumber() == accountNumber ) return &customer;
        
    }
    return nullptr;
}


//admin Menu excution
void adminMenu (Admin &admin) {
    int choice;
    do{
        admin.displayAdminOptions();
        cout<<"Enter your Choice: ";
        cin>>choice;
        clearScreen();
        
        switch (choice) {
            case 1:{
            string name , accountNumber;
            double initialBalance;
            cout<<"Enter the Name of customer: ";
            cin.ignore();
            getline(cin, name);
            cout<<"Enter the Account Number: ";
            cin >> accountNumber;
            cout<<"Enter the inital balance: ";
            cin>>initialBalance;
            customers.push_back(Customer(name , accountNumber , initialBalance));
            cout<<"Customer Added Sucessfully ! "<<endl;
            break;
         }
            case 2: {
                if(customers.empty()){
                    cout<<"No customers Available. "<<endl;
                    
                }else{
                    cout<<"Customer list\n";
                    for(const auto &customer : customers){
                        cout<<"- "<<customer.getName() << "(Account : "<<customer.getAccountNumber()
                        <<" , Balance: ₹ "<<fixed<<setprecision(2)<<customer.getBalance()<<")" <<endl;
                    }
                }
                break;
            }
            case 3: {
              cout<<"Exiting the Admin Menu...........bye bye "<<endl;
              break;
            }
            default:
            cout<<"Invlaid choice . Please try Again. "<<endl;
        }
    }while(choice != 3);
}

//customer Menu
void customerMenu(Customer &customer){
    int choice;
    do{
        customer.displayCustomerOptions();
        cout<<"Enter Your Choice: ";
        cin>>choice;
        clearScreen();
        
        
        switch(choice) {
            case 1:{
                double amount;
                cout<<"Enter amount to Deposit: ";
                cin>>amount;
                customer.deposit(amount);
                break;
            }
            case 2: {
                double amount;
                cout<<"Enter the amount to withdraw: ";
                cin>>amount;
                customer.withdraw(amount);
                break;
            }
            case 3: {
                cout<<"Current Balance : ₹ " <<fixed<< setprecision(2)<<customer.getBalance()<<endl;
                break;
            }
            case 4:{
                string fdName;
                double amount;
                cout<<"Enter FD name : ";
                cin.ignore();
                getline(cin, fdName);
                cout<<"Enter FD amount : ";
                cin>>amount;
                customer.createFD(fdName, amount);
                break;
            }
            case 5 :{
                customer.viewFDs();
                break;
            }
            case 6 :{
                string details;
                cout<<"Enter Gold deposit details: ";
                cin.ignore();
                getline(cin, details);
                customer.depositGold(details);
                break;
            }
            case 7 :{
                customer.viewGoldDeposits();
                break;
            }
            case 8 : {
                string details;
                cout<<"Enter the legal documents: ";
                cin.ignore();
                getline(cin,details);
                customer.depositDocument(details);
                break;
            }
            case 9 :
                customer.viewDocumentDeposits();
                break;
            
            case 10 : 
                cout<<"Exiting Customer Menu .... bye !!!"<<endl;
                break;
            default: 
                cout<<"invalid choice  !! please try again ."<<endl;
            
            
        }
    }while(choice !=10);
}

//main function
int main(){
    Admin admin("admin", "password");
    int userType;
    do{
        cout<< " \n [welcome to Banking Management System] \n1. Admin Login\n2. Customer Login\n3. Exit\nEnter your Choice : ";
        cin>>userType;
        clearScreen();
        
        switch(userType){
            case 1: {
                string uname , pwd;
                cout<<"Enter Admin Username: ";
                cin>>uname;
                cout<<"Enter Admin password: ";
                cin>>pwd;
                if(admin.authenticate(uname , pwd)){
                    cout<<"Admin login Sucessfull ! "<<endl;
                    adminMenu(admin);
                }else{
                    cout<<"Invlaid admin creditionals!"<<endl;
                }
                break;
            }
            case 2: {
                string accountNumber;
                cin>>accountNumber;
                Customer *customer = findCustomer(accountNumber);
                if(customer){
                    cout<<"customer login Sucessfull ! "<<endl;
                    customerMenu(*customer);
                }else{
                    cout<<"customer Not found "<<endl;
                }
                break;
            }
            case 3:
                cout<<"Exiting Banking Management System . Goodbye!"<<endl;
                break;
            default:
                cout<<"Invlaid Choice! please try again. "<<endl;
        }
        
    }while(userType !=3);
    return 0;
}