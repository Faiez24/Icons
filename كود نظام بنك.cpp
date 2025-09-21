#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <openssl/sha.h>
#include <cstdlib>

using namespace std;

struct Account {
    string username;
    string passwordHash;
    string pin;
    double balance;
};

vector<Account> accounts = {
    {"ahmed","", "1234", 1500.0},
    {"sara","", "4321", 2000.0},
    {"mohammed","", "5678", 500.0}
};

Account* currentAccount = nullptr;

string sha256(const string str){
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)str.c_str(), str.size(), hash);
    stringstream ss;
    for(int i=0;i<SHA256_DIGEST_LENGTH;i++)
        ss << hex << setw(2) << setfill('0') << (int)hash[i];
    return ss.str();
}

void sendNotification(const string& username, const string& message){
    string filename = username + "_notifications.txt";
    ofstream file(filename, ios::app);
    file << message << endl;
    file.close();
}

void showNotifications(const string& username){
    string filename = username + "_notifications.txt";
    ifstream file(filename);
    string line; bool hasNotif=false;
    cout << "\n===== الإشعارات =====\n";
    while(getline(file,line)){ cout << line << endl; hasNotif=true; }
    file.close();
    if(!hasNotif) cout << "📭 لا توجد إشعارات.\n";
    ofstream clearFile(filename, ios::trunc); clearFile.close();
    cout << "====================\n";
}

bool twoFA(){
    srand(time(0));
    int code = rand()%9000 + 1000;
    cout << "كود التحقق 2FA: " << code << endl;
    int input;
    cout << "ادخل كود التحقق: "; cin >> input;
    return input == code;
}

bool login(){
    cout << "===== تسجيل الدخول =====\n";
    for(auto &acc : accounts){
        if(acc.passwordHash=="") acc.passwordHash = sha256(acc.username+"123");
    }
    string username, password;
    cout << "اسم المستخدم: "; cin >> username;
    cout << "كلمة المرور: "; cin >> password;
    string passHash = sha256(password);
    for(auto &acc: accounts){
        if(acc.username==username && acc.passwordHash==passHash){
            currentAccount = &acc;
            if(twoFA()){
                cout << "تم تسجيل الدخول بنجاح!\n";
                return true;
            } else {
                cout << "كود 2FA غير صحيح!\n";
                return false;
            }
        }
    }
    cout << "اسم المستخدم أو كلمة المرور خاطئة!\n";
    return false;
}

void bankingConsole(){
    while(true){
        cout << "\n===== بنكك الشخصي =====\n";
        cout << "1- عرض الرصيد\n2- إيداع\n3- سحب\n4- تحويل\n5- الإشعارات\n6- إعادة تعيين كلمة المرور\n0- خروج\nاختيار: ";
        int choice; cin >> choice;
        if(choice==0) break;
        if(choice==1) cout << "رصيدك: " << currentAccount->balance << " ريال\n";
        else if(choice==2){
            double amt; cout << "ادخل مبلغ الإيداع: "; cin >> amt;
            currentAccount->balance += amt;
            cout << "تم الإيداع.\n"; 
            sendNotification(currentAccount->username,"تم إيداع "+to_string(amt)+" ريال");
        }
        else if(choice==3){
            double amt; cout << "ادخل مبلغ السحب: "; cin >> amt;
            if(amt<=currentAccount->balance){
                currentAccount->balance -= amt;
                cout << "تم السحب.\n";
                sendNotification(currentAccount->username,"تم سحب "+to_string(amt)+" ريال");
            } else cout << "الرصيد غير كافي!\n";
        }
        else if(choice==4){
            string rec; double amt;
            cout << "ادخل اسم المستلم: "; cin >> rec;
            cout << "ادخل المبلغ: "; cin >> amt;
            Account* receiver=nullptr;
            for(auto &acc: accounts) if(acc.username==rec){ receiver=&acc; break;}
            if(receiver==nullptr) cout << "المستلم غير موجود!\n";
            else if(amt>currentAccount->balance) cout << "الرصيد غير كافي!\n";
            else{
                currentAccount->balance-=amt; receiver->balance+=amt;
                cout << "تم التحويل.\n";
                sendNotification(currentAccount->username,"تم تحويل "+to_string(amt)+" إلى "+receiver->username);
                sendNotification(receiver->username,"استلمت "+to_string(amt)+" من "+currentAccount->username);
            }
        }
        else if(choice==5) showNotifications(currentAccount->username);
        else if(choice==6){
            string oldPIN, newPass;
            cout << "ادخل PIN: "; cin >> oldPIN;
            if(oldPIN==currentAccount->pin){
                cout << "ادخل كلمة المرور الجديدة: "; cin >> newPass;
                currentAccount->passwordHash = sha256(newPass);
                cout << "تم تغيير كلمة المرور بنجاح!\n";
            } else cout << "PIN خاطئ!\n";
        }
    }
}

int main(){
    if(login()) bankingConsole();
    cout << "شكراً لاستخدامك البنك!\n";
    return 0;
}   