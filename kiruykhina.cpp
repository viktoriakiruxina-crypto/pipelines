#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

struct pipe {
    string name = "";
    double l = 0.0;
    double d = 0.0;
    bool status = false;
};

struct station {
    string name = "";
    int shop = 0;
    int active_shop = 0;
    string class_stantion = ""; 
};

void input_pipe(pipe& a) {
    string v;
    char p;
    while (true) 
    {
        cout << "input name:";
        getline(cin, a.name);
        if (a.name != "") {
            break;
        }
    }


    while (true) {
        cout << "input l:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.l && !(ss >> p) && a.l > 0) 
            break;
    }

    while (true) {
        cout << "input d:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.d && !(ss >> p) && a.d > 0) break;
    }

    while (true) {
        cout << "input status 1 - work, 0 - stop:";
        getline(cin, v);
        a.status = (v == "1");
        if (v == "1" || v == "0") break;
    }

}

void input_station (station& a) {
    string v;
    char p;

    cout << "input name:";
    getline(cin, a.name);

    while (true) {
        cout << "input shop:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.shop && !(ss >> p) && a.shop > 0) 
            break;
    }

    while (true) {
        cout << "input active shop:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.active_shop && !(ss >> p) && a.active_shop >= 0 && a.active_shop <= a.shop) 
            break;
    }
    cout << "input class station:";
    getline(cin, a.class_stantion);
}

void print_pipe(const pipe& a) {
    cout << "name:" << a.name << endl;
    cout << "lenth:" << a.l << endl;
    cout << "diametr:" << a.d << endl;
    cout << "status:" << a.status << endl;
}

void print_station(const station& a) {
    cout << "name:" << a.name << endl;
    cout << "shop:" << a.shop << endl;
    cout << "active shop:" << a.active_shop << endl;
    cout << "class station:" << a.class_stantion << endl;
}

void edit_pipe_status(pipe& a) {
    string v;
    if (a.status) cout << (a.status? "working" : "is repair") << endl;
    while (true) {
        cout << "input new status 1 - work, 0 - stop: ";
        getline(cin, v);
        if (v == "1") {
            a.status = true;
            break;
        } else if (v == "0") {
            a.status = false;
            break;
        }
    }
    cout << (a.status? "working" : "is repair") << endl;
}

void activation_shop(station& a) {
    if (a.active_shop < a.shop) {
        a.active_shop++;
        cout << "active shops: " << a.active_shop << " of " << a.shop << endl;
    } else cout << "all shops active" << endl;
}

void stop_shop(station& a) {
    if (a.active_shop > 0) {
        a.active_shop--;
        cout << "active shops: " << a.active_shop << " of " << a.shop << endl;
    } else cout << "no active shops" << endl;  
}

void edit_station_menu(station& a) {
    string c;
    while (true) {
        cout << "STATION" << endl;
        cout << "name: " << a.name << endl;
        cout << "active shops: " << a.active_shop << " of " << a.shop << endl;
        cout << "to run shop - 1\nstop shop - 0\nclose - any symbol: ";
        getline(cin, c);
        if (c == "1") activation_shop(a);
        else if (c == "0") stop_shop(a);
        else break;
    }
}

void save_station(station& b, const bool& onestation_status){
ofstream file("pipeline.txt");
    
    if (!file.is_open()) {
        cout << "error" << endl;
    } else {
        if (!onestation_status) {
            cout << "nothing save in station" << endl;
        } else {
            if (onestation_status) {//!!
                file << "STATION" << endl;
                file << b.name << endl;
                file << b.shop << endl;
                file << b.active_shop << endl;
                file << b.class_stantion << endl;
                cout << "saved station!" << endl;
            }

        }
        file.close();
    }
}

void save_pipe(pipe& a, bool onepipe_status) {
    ofstream file("pipeline.txt");
    
    if (!file.is_open()) {
        cout << "error" << endl;
    } else {
        if (!onepipe_status) {
            cout << "nothing save in pipe" << endl;
        } else {
            if (onepipe_status) {
                file << "PIPE" << endl;
                file << a.name << endl;
                file << a.l << endl;
                file << a.d << endl;
                file << a.status << endl;
                cout << "saved pipe!" << endl;
            }
            

        }
        file.close();
    }
}

void save(pipe& a, station& b, bool onepipe_status, bool onestation_status) {
    ofstream file("pipeline.txt");
    
    if (!file.is_open()) {
        cout << "error" << endl;
    } else {
        if (!onepipe_status && !onestation_status) {
            cout << "nothing save" << endl;
        } else {
            save_pipe(a, onepipe_status);
            save_station(b, onestation_status);
        }
        file.close();
    }
}

void read(pipe& a, station& b, bool& onepipe_status, bool& onestation_status) {
    string f;
    if (onepipe_status || onestation_status) {
        cout << "yze est! overwrite? 1 - yes: ";
        getline(cin, f);
        if (f != "1") return;
    }

    ifstream file("pipeline.txt");
    
    if (!file.is_open()) {
        cout << "error" << endl;
    } else {
        string t;
        char extra;
        while (getline(file, t)) {
            if (t == "PIPE") {
                getline(file, a.name);
                getline(file, t);
                stringstream ss(t);
                if (ss >> a.l && !(ss >> extra)) {
                } else {
                    cout << "error!" << endl;
                    file.close();
                    return;
                }
                getline(file, t);
                stringstream ss_d(t);
                if (ss_d >> a.d && !(ss_d >> extra)) {
                } else {
                    cout << "error!" << endl;
                    file.close();
                    return;
                }
                getline(file, t);
                a.status = (t == "1");
                onepipe_status = true;
            }
            else if (t == "STATION") {
                getline(file, b.name);
                getline(file, t);
                stringstream ss_s(t);
                if (ss_s >> b.shop && !(ss_s >> extra)) {
                } else {
                    cout << "error!" << endl;
                    file.close();
                    return;
                }
                getline(file, t);
                stringstream ss_a(t);
                if (ss_a >> b.active_shop && !(ss_a >> extra)) {
                } else {
                    cout << "error!" << endl;
                    file.close();
                    return;
                }
                getline(file, b.class_stantion);
                onestation_status = true;

            }
        }
        if (a.l && b.shop) cout << "read all" << endl;
        else if (a.l) cout << "read pipe" << endl;
        else if (b.shop) cout << "read ks" << endl;
        else if (!a.l && !b.shop) cout << "nothing read" << endl;
        file.close();
    }
}


void print_menu() {
    cout << "     MENU" << endl;
    cout << "1 - add pipe" << endl;
    cout << "2 - add station" << endl;
    cout << "3 - view all" << endl;
    cout << "4 - edit pipe status" << endl;
    cout << "5 - edit station" << endl;
    cout << "6 - save" << endl;
    cout << "7 - read" << endl;
    cout << "0 - exit" << endl;
    cout << "choose action: ";
}

int main() {
    pipe onepipe;
    station onestation;
    bool onepipe_status = false;
    bool onestation_status = false;
    while (true) {
        print_menu();
        string v;
        getline(cin, v);
        stringstream ss(v);
        char c, p;
        
        if (!(ss >> c) || (ss >> p)) {
            cout << "input correctt value" << endl;
            continue;
        }
        
        switch (c) {
            case '0':
                return 0;
            case '1':
                if (onepipe_status) {
                    cout << "truba est! overwrite? yes - 1: ";
                    string a;
                    getline(cin, a);
                    if (a == "1") input_pipe(onepipe);
                  
                } else {                    
                    input_pipe(onepipe);    
                    onepipe_status = true;  
                }
                break;
            case '2':                  
                if (onestation_status) {    
                    cout << "Station est! overwrite? 1 - yes: ";
                    string a;
                    getline(cin, a);
                    if (a == "1") {
                        input_station(onestation);
                    }
                } else {
                    input_station(onestation);
                    onestation_status = true;
                }
                break;

            case '3':                       
                if (!onepipe_status && !onestation_status) {
                    cout << "nothing to show" << endl;    
                } else {
                    if (onepipe_status) {    
                        print_pipe(onepipe);
                    } else {
                        cout << "no pipe" << endl; 
                    }

                    if (onestation_status) {
                            print_station(onestation);
                    } else {
                            cout << "no station" << endl; 
                    }
                }
                break;

            case '4':
                if (onepipe_status) {
                    edit_pipe_status(onepipe);
                } else {
                    cout << "no pipe" << endl;
                }
                break;

            case '5':
                if (onestation_status) { 
                    edit_station_menu(onestation);
                } else {
                    cout << "no station" << endl;
                }
                break;

            case '6':
                save(onepipe, onestation, onepipe_status, onestation_status);
                break;

            case '7':
                read(onepipe, onestation, onepipe_status, onestation_status);
                break;
            default:
                cout << "input correct value" << endl;
                break;
            
        }
    }
    return 0;
}