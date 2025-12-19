#include <iostream>
#include<vector>
#include<fstream>
#include<sstream>
using namespace std;
 

class content{
    public:

    string title;
    string genre;
    double rating;
    bool is_rented = false;

    void displaybasic(){
        cout << "Title: " << title << endl;
        cout << "genre: " << genre << endl;
        cout << "rating: " << rating << endl;
        cout << "Rented: " << (is_rented ? "Yes" : "No") << endl;
    }

    virtual float getrentcost() = 0;
};

class movie : public content{
    public:
    int duration;
    float rentcost;

    float getrentcost() override{
        return rentcost;
    }

    void display(){
        cout << "Movie" << endl;
        displaybasic();
        cout << "Duration: " << duration << "mins" << endl;
        cout << "Rentcost: $" << rentcost << endl;
    }

};

class tvshow : public content{
    public:
    int seasons;
    float rentcostperseason;

    float getrentcost() override{
        return rentcostperseason;
    }

    void display(){
        cout << "TV Show" << endl;
        displaybasic();
        cout << "Seasons: " << seasons << endl;
        cout << "Rent per Season: $" << rentcostperseason << endl;
    }

};

class inventory{
    public:
    vector<content*> items;

    void add(content *c){
        items.push_back(c);
    }

    void display_all(){
        for(content* c : items){
            c->displaybasic();
            cout << "----------" << endl;
        }
    }

    content* find_by_title(string name){
        for(content* i : items){
            if(i->title == name) return i;
        }
        return nullptr;
    }

    void save_to_file() {
    ofstream file("inventory.txt");

    for (content* c : items) {
        movie* m = dynamic_cast<movie*>(c);
        tvshow* t = dynamic_cast<tvshow*>(c);

        if (m) {
            file << "MOVIE|" << m->title << "|"
                 << m->genre << "|"
                 << m->rating << "|"
                 << m->duration << "|"
                 << m->rentcost << endl;
        }
        else if (t) {
            file << "TVSHOW|" << t->title << "|"
                 << t->genre << "|"
                 << t->rating << "|"
                 << t->seasons << "|"
                 << t->rentcostperseason << endl;
        }
    }

    file.close();
}void load_from_file() {
    ifstream file("inventory.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string type;
        getline(ss, type, '|');

        if (type == "MOVIE") {
            movie* m = new movie();
            string temp;

            getline(ss, m->title, '|');
            getline(ss, m->genre, '|');
            getline(ss, temp, '|'); m->rating = stod(temp);
            getline(ss, temp, '|'); m->duration = stoi(temp);
            getline(ss, temp, '|'); m->rentcost = stof(temp);

            items.push_back(m);
        }
        else if (type == "TVSHOW") {
            tvshow* t = new tvshow();
            string temp;

            getline(ss, t->title, '|');
            getline(ss, t->genre, '|');
            getline(ss, temp, '|'); t->rating = stod(temp);
            getline(ss, temp, '|'); t->seasons = stoi(temp);
            getline(ss, temp, '|'); t->rentcostperseason = stof(temp);

            items.push_back(t);
        }
    }

    file.close();
}




};


class user{
    public:

    string username;
    vector<string> renteditems;
    float totaldue = 0;

    user(string u){
        username = u;
    }

    void rent(content* c){
        if(c->is_rented){
            cout << "Content already rented" << endl;

            return;
        }
        
        c->is_rented = true;
        renteditems.push_back(c->title);
        totaldue += c->getrentcost();
        cout << "Rented Successfully!" << endl;
    }

    void show_rented_items(){
        cout << "Rented items:" << endl;
        for(string s : renteditems){
            cout << "- " << s << endl; 
        }
    }

    void total_dues(){
        cout << "Total Dues: $" << totaldue << endl;
    }


};

class admin{
    
    string password = "ads123";

    public:
    bool login(string s){
        if( s == password) return true;
    }



};

void user_menu(user& u, inventory& inv) {
    int choice;
    while (true) {
        cout << "\n--- USER MENU ---\n";
        cout << "1. Browse Content\n";
        cout << "2. Rent Content\n";
        cout << "3. View Rented Items\n";
        cout << "4. View Total Due\n";
        cout << "5. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            inv.display_all();
        }
        else if (choice == 2) {
            string title;
            cout << "Enter content title: ";
            cin.ignore();
            getline(cin, title);

            content* c = inv.find_by_title(title);
            if (c)
                u.rent(c);
            else
                cout << "Content not found\n";
        }
        else if (choice == 3) {
            u.show_rented_items();
        }
        else if (choice == 4) {
            u.total_dues();
        }
        else if (choice == 5) {
            cout << "Logging out...\n";
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }
}

void admin_menu(inventory& inv) {
    int choice;
    while (true) {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Add Movie\n";
        cout << "2. Add TV Show\n";
        cout << "3. View Inventory\n";
        cout << "4. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            movie* m = new movie();
            cout << "Title: ";
            cin.ignore();
            getline(cin, m->title);
            cout << "Genre: ";
            getline(cin, m->genre);
            cout << "Rating: ";
            cin >> m->rating;
            cout << "Duration: ";
            cin >> m->duration;
            cout << "Rent Cost: ";
            cin >> m->rentcost;

            inv.add(m);
            cout << "Movie added\n";
        }
        else if (choice == 2) {
            tvshow* t = new tvshow();
            cout << "Title: ";
            cin.ignore();
            getline(cin, t->title);
            cout << "Genre: ";
            getline(cin, t->genre);
            cout << "Rating: ";
            cin >> t->rating;
            cout << "Seasons: ";
            cin >> t->seasons;
            cout << "Rent per Season: ";
            cin >> t->rentcostperseason;

            inv.add(t);
            cout << "TV Show added\n";
        }
        else if (choice == 3) {
            inv.display_all();
        }
        else if (choice == 4) {
            cout << "Admin logged out\n";
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }
}


int main (){
    inventory netflix;
    netflix.load_from_file();


    /*movie* m1 = new movie();
    m1->title = "Dhurandhar";
    (*m1).genre = "Action";
    (*m1).rating = 8.9;
    m1->duration = 210;
    m1->rentcost = 400;
    netflix.add(m1);

    tvshow* t1 = new tvshow();
    t1->title = "Stranger Things";
    t1->genre = "Fiction";
    t1->rating = 9.2;
    t1->seasons = 4;
    t1->rentcostperseason = 200;
    netflix.add(t1);

    //m1.display();
    //cout << "----------" << endl;
    //t1.display();

    
    
    //netflix.display_all();

    //user u1("mahi");
    //u1.rent(m1);
    //u1.rent(t1);
   // u1.show_rented_items();
    //u1.total_dues();*/

    while (true) {
        int choice;
        cout << "\n=== NETFLIX SYSTEM ===\n";
        cout << "1. User Login\n";
        cout << "2. Admin Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string uname;
            cout << "Enter username: ";
            cin.ignore();
            getline(cin, uname);
            user u(uname);
            user_menu(u, netflix);
        }
        else if (choice == 2) {
            admin a;
            string pass;
            cout << "Enter admin password: ";
            cin >> pass;
            if (a.login(pass)) {
                admin_menu(netflix);
            } else {
                cout << "Wrong password\n";
            }
        }
        else if (choice == 3) {
            cout << "Exiting system...\n";
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }

    netflix.save_to_file();


    return 0;
}
