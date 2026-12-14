#include <iostream>
#include <unistd.h>
#include <conio.h>
#include <fstream>
#include <ctime>
#include <iomanip>

using namespace std;
class PomodoroTimer {
private:
    char ch;
    int  workDuration, breakDuration, totalWorkTime, totalBreakTime, sessionsCompleted, flag, answer, min, sec;

public:
    PomodoroTimer(double workDuration, double breakDuration)
        : totalWorkTime(totalWorkTime), totalBreakTime(totalBreakTime),
          workDuration(workDuration), breakDuration(breakDuration),
          sessionsCompleted(sessionsCompleted), min(0), sec(0), flag(flag) {}

    int pomodoro( int answer, int totalWorkTime, int workDuration, int sessionsCompleted, int totalBreakTime, int breakDuration, int min, int sec, int flag){

    //έλεγχος για τον αν είναι η εκκίνηση της εφαρμογής για να εμφανίσει ανάλογο μήνυμα
    if(flag == 1){
    system("cls");
    cout << "Hello, here are the options that you have while using this program." << endl;
    cout << "1: to start a new pomodoro session." << endl;
    cout << "2: to change the duration of the work timer and the break timer." << endl;
    cout << "3: to check your statistics (completed sessions, total work time, total break time)." << endl;
    cout << "4: to close the program." << endl;
    cin >> answer;
    flag = 0;
    }
    
    //μετά την πρώτη ενέργεια τοu χρήστη το μήνυμα αλλάζει
    else{
    cout << "What is the next thing you want to do?" << endl;
    cout << "1: to start a new pomodoro session." << endl;
    cout << "2: to change the duration of the work timer and the break timer." << endl;
    cout << "3: to check your statistics (completed sessions, total work time, total break time)." << endl;
    cout << "4: to close the program." << endl;
    cin >> answer;
    }

    //έλεγχος λάθος δήλωσης απο τον χρήστη
    while(answer != 1 and answer != 2 and answer != 3 and answer != 4){
        system("cls");
        cin.clear();
        cin.ignore(100, '\n');
        cout << "Invalid input. Please enter again." << endl;
        cout << "1: to start a new pomodoro session." << endl;
        cout << "2: to change the duration of the work timer and the break timer." << endl;
        cout << "3: to check your statistics (completed sessions, total work time, total break time)." << endl;
        cout << "4: to close the program." << endl;
        cin >> answer;
    }

    //αντίστροφη μέτρηση εργασίας
    if( answer == 1){
        sec=60;
        min = workDuration-1;
        cout<<"Press s to start\n";
        ch >> answer;
    while(ch != 's' and ch != 'S'){
        system("cls");
        cout<<"Press s to start\n";
        ch >> answer;
        }

    //έλεγχος για τον αν έχει πατηθεί το s για να ξεκινήσει το χρονόμετρο
    while (ch == 's'){
        while(!_kbhit() and min >= 0) {
            system("cls");
            cout << "work duration " << workDuration << "min: "<< min << ":" << sec << endl;
            cout<<"press any key to pause";
            sec--;
            if (sec == 0) {
                min--;
                sec = 60;
                }
            //αν το min γίνει μικρότερο του 0 οι τιμές αλλάζουν (workDuration,sessionsCompleted)
            if (min < 0){
                sessionsCompleted++;
                totalWorkTime = totalWorkTime + workDuration;
                break;
            }
            //αναμονή 1 δευτερόλεπτο για να δουλέψει σωστά το χρονόμετρο
            sleep(1);
        }
        if(min < 0){
            break;
        }
        _getch();
        //αν γίνει παύση ζητάει το s για να συνεχίσει και το c για να επιστρέψει στο αρχικό μενού
        cout<<"the time after pausing is ";
        cout<< min << ":" << sec << endl;
        cout<<"If you want to resume the timer press s, if you want to stop the current timer press c." << endl;
        ch = getch();
        //έλεγχος αν δίνετε σωστό γράμμα απο το πληκτρολόγιο
        while(ch != 's' and ch != 'c'){
            if (min < 0){
              sessionsCompleted++;
              totalWorkTime = totalWorkTime + workDuration;
              break;
            }
            system("cls");
            cout<<"the time after pausing is ";
            cout<< min << ":" << sec <<endl;
            cout<<"If you want to resume the timer press s, if you want to stop the current timer press c." << endl;
            ch = getch();
        }
        if(min <0){
          flag=1;
          break;
        }
    }
    if(min <0){while(min <0){
      flag=1;
      break;
    }}
    system("cls");
    //έλεγχος αν δοθεί το γράμμα c να επιστρέψει στο αρχικό μενού
    if(ch == 'c') 
    while (ch == 'c')
    {
      //αν η συνέδρια δεν ολοκληρωθεί σωστά αποθηκεύει στο αρχείο κειμένου το παρακάτω μήνυμα
      time_t currentTime = time(nullptr);
      tm* localTime = localtime(&currentTime);
      ofstream outputFile("pomodoro_project.txt", ios::app);
      if (outputFile.is_open()) {
        outputFile << "Current date and time: "
                   << put_time(localTime, "%Y-%m-%d %H:%M:%S") << endl;
        outputFile << "Pomodoro session did not finished complitly." << endl;
        outputFile << "--------------------------------------------" <<endl;
        outputFile.close();
        cout << "Stats saved to file: " << "pomodoro_project.txt" << endl;
    }
      break;
    }
    
    //αντίστροφη μέτρηση διαλύματος
    sec = 60; 
    min = breakDuration-1;
    while (min >= 0) {
      if (ch == 'c'){
        break;
      }
      system("cls");
      cout << "break duration " << breakDuration << "min: "<< min << ":" << sec << endl;
      sec--;
      if (sec == 0) {
        min--;
        sec = 60;
      }
      sleep(1);
    }
    system("cls");
    if (min < 0){
      //αποθήκευση στατιστικών ημερομηνίας και ώρας στο αρχείο κειμένου
      totalBreakTime = totalBreakTime + breakDuration;
      time_t currentTime = time(nullptr);
      tm* localTime = localtime(&currentTime);
      ofstream outputFile("pomodoro_project.txt", ios::app);
      if (outputFile.is_open()) {
        outputFile << "Current date and time: "
                   << put_time(localTime, "%Y-%m-%d %H:%M:%S") << endl;
        outputFile << "You completed " << sessionsCompleted << " sessions in total." << endl;
        outputFile << "Your total work time was " << totalWorkTime << " minutes." << endl;
        outputFile << "Your total break time was " << totalBreakTime << " minutes." << endl;
        outputFile << "------------------------------------------" <<endl;
        outputFile.close();
        cout << "Stats saved to file: " << "pomodoro_project.txt" << endl;
    }
    }
        pomodoro( answer, totalWorkTime, workDuration, sessionsCompleted, totalBreakTime, breakDuration, min, sec, flag);
    }

    //αλλαγή τιμών στο χρονόμετρο
    else if( answer == 2){
        system("cls");
        cin.clear();
        cin.ignore(100, '\n');
        cout << "How long do you want you work period to be?" << endl;
        cin >> workDuration;
        cin.clear();
        cin.ignore(100, '\n');
        cout << "How long do you want you break period to be?" << endl;
        cin >> breakDuration;
        cin.clear();
        cin.ignore(100, '\n');
        system("cls");
        pomodoro( answer, totalWorkTime, workDuration, sessionsCompleted, totalBreakTime, breakDuration, min, sec, flag );
    }

    //εμφάνιση στατιστικών στο χρήστη
    else if( answer == 3){
        system("cls");
        cout << "You completed "<<sessionsCompleted<<" sessions in total." <<endl;
        cout << "Your total work time was "<<totalWorkTime<<" minutes." <<endl;
        cout << "Your total break time was "<<totalBreakTime<<" minutes." <<endl;
        
        pomodoro( answer, totalWorkTime, workDuration, sessionsCompleted, totalBreakTime, breakDuration, min, sec, flag );
    }

    //κλείσιμο εφαρμογής
    if (answer == 4){
        system("cls");
        exit;
    }

};
};

int main() {
    int workDuration = 25, breakDuration = 5, totalWorkTime = 0, totalBreakTime = 0, sessionsCompleted = 0, flag=1, answer, min, sec;

    PomodoroTimer timer(workDuration, breakDuration);
    flag = timer.pomodoro( answer, totalWorkTime, workDuration, sessionsCompleted, totalBreakTime, breakDuration, min, sec,flag);

    return 0;
}