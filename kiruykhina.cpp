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
    cout << "input name:";
    getline(cin, a.name);

    while (true) {
        cout << "input l:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.l && !(ss >> p) && a.l > 0) break;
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
        if (ss >> a.shop && !(ss >> p) && a.shop > 0) break;
    }

    while (true) {
        cout << "input active shop:";
        getline(cin, v);
        stringstream ss(v);
        if (ss >> a.active_shop && !(ss >> p) && a.active_shop >= 0 && a.active_shop <= a.shop) break;
    }
    cout << "input class station:";
    getline(cin, a.class_stantion);
}

void print_pipe(pipe& a) {
    cout << "name:" << a.name << endl;
    cout << "lenth:" << a.l << endl;
    cout << "diametr:" << a.d << endl;
    cout << "status:" << a.status << endl;
}

void print_station(station& a) {
    cout << "name:" << a.name << endl;
    cout << "shop:" << a.shop << endl;
    cout << "active shop:" << a.active_shop << endl;
    cout << "class station:" << a.class_stantion << endl;
}

void print_all(pipe& a, station& b) {
    cout << "PIPE" << endl;
    cout << "name:" << a.name << endl;
    cout << "lenth:" << a.l << endl;
    cout << "diametr:" << a.d << endl;
    cout << "status:" << a.status << endl;

    cout << "STATION" << endl;
    cout << "name:" << b.name << endl;
    cout << "shop:" << b.shop << endl;
    cout << "active shop:" << b.active_shop << endl;
    cout << "class station:" << b.class_stantion << endl;
}

void edit_pipe_status(pipe& a) {
    string v;
    if (a.status == true) cout << "pipe status: in work" << endl;
    else cout << "pipe status: stop" << endl;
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
    if (a.status) {
        cout << "Status changed to: Working" << endl;
    } else {
        cout << "Status changed to: In repair" << endl;
    }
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
        cout << "to run shop - 1\nstop shop - 0\nclose - any symbol";
        getline(cin, c);
        if (c == "1") activation_shop(a);
        else if (c == "0") stop_shop(a);
        else break;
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
            if (onepipe_status) {
                file << "PIPE" << endl;
                file << a.name << endl;
                file << a.l << endl;
                file << a.d << endl;
                file << a.status << endl;
            }
            
            if (onestation_status) {
                file << "STATION" << endl;
                file << b.name << endl;
                file << b.shop << endl;
                file << b.active_shop << endl;
                file << b.class_stantion << endl;
            }
            
            cout << "saved!" << endl;
        }
        file.close();
    }
}

void read(pipe& a, station& b, bool& onepipe_status, bool& onestation_status) {
    ifstream file("pipeline.txt");
    
    if (!file.is_open()) {
        cout << "error" << endl;
    } else {
        string m;
        string t;
        
        while (getline(file, m)) {
            if (m == "PIPE") {
                getline(file, a.name);
                getline(file, t);
                a.l = stod(t);
                getline(file, t);
                a.d = stod(t);
                getline(file, t);
                a.status = (t == "1");
                onepipe_status = true;
            }
            else if (m == "STATION") {
                getline(file, b.name);
                getline(file, t);
                b.shop = stoi(t);
                getline(file, t);
                b.active_shop = stoi(t);
                getline(file, b.class_stantion);
                onestation_status = true;
            }
        }
        
        file.close();
        cout << "read!" << endl;
    }
}

int main() {
    pipe onepipe;
    station onestation;
    bool onepipe_status = false;
    bool onestation_status = false;
    while (true) {
        
    }
    return 0;
}

