#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <thread>
#include<chrono>
#include <ctime>
#include<sstream>

using namespace std;


struct Reminder{
    string msg;
    int year, month , day , hour , minute;
};
// saving new reminder to the file
//
void saveReminder(Reminder r){
    ofstream fout("reminder.txt",ios::app);
    if (!fout){
        cout << "File not opened";
        return;
    }
    fout << r.year << " "
         << r.month<<" "
         << r.day << " "
         << r.hour << " "
         << r.minute <<" "
         << r.msg << " \n";

    fout.close();
    cout << "REMINDER is saved" << endl;
}

vector<Reminder> loadReminders(){

    ifstream fin("reminder.txt");

    vector<Reminder> reminders;
    if (!fin){
        cout << "file not there "<<endl;
    }
       string line;
    while (getline(fin, line)){
        stringstream ss(line);
        Reminder r;
        ss >> r.year >> r.month >> r.day >> r.hour >> r.minute;
        getline(ss, r.msg); // leftover will go to the message
         if (!r.msg.empty() && r.msg[0] == ' ')
             r.msg.erase(0,1);

         reminders.push_back(r);
    }
    fin.close();
    return reminders;
}


bool isTimeMatch(Reminder r, int y , int m , int d , int h , int min){
    if (r.year == y && r.month == m && r.day== d && r.hour == h && r.minute == min ){
        return true;
    }
    else{
        return false;
    }
}

void show_pop(string msg){
    cout << "\a";  // terminal bell character ha ah

    cout << "\033[1;31m============================\033[0m\n";
    cout << "\033[1;33m 🔔 REMINDER TIME! 🔔\033[0m\n";
    cout << "\033[1;36m ➤ " << msg << "\033[0m\n";
    cout << "\033[1;31m============================\033[0m\n\n";

}
int main(){
    int choice;
    cout <<" WELCOME TO REMINDER APP : "<< endl;
    cout<< "1. Add reminder \n";
    cout<<"2. reminder checker \n";
   cout<< "3. Exit\n";
  cin >> choice;
 cin.ignore(); // to flush new line

 switch (choice){
     case 1: {
         Reminder r;
         cout << "Please enter reminder message : \n";
         getline(cin, r.msg);
         cout << "enter the info in the following format : (YYYY MM DD HH MIN) \n";

         cin >> r.year >> r.month >> r.day >> r.hour >> r.minute;
         cin.ignore();
         saveReminder(r);
         cout << "reminder saved" << endl;
         break;
     }

     case 2:{
         cout << "checking for reminder int every 30 sec \n";

         while(true){
             time_t  now = time(0);
             tm * l = localtime(&now);
             int y = 1900 + l->tm_year;
             int m = 1 + l->tm_mon;
             int d = l->tm_mday;
             int h = l->tm_hour;
             int min = l->tm_min;

             vector<Reminder> reminders = loadReminders();

             for (auto r : reminders){
                 if (isTimeMatch(r, y, m, d, h, min)){
                     show_pop(r.msg);
                 }
             }
             this_thread::sleep_for(chrono::seconds(10)); // wait for 10 ses
         }
         break;
     }
     default :
          cout << "BYE have a good day"<<endl;
          break;
 }
   return 0;

}
