#include <iostream>
#include <vector>
using namespace std;

class School {
public:
    int id;
    string name;
    School(int id, string name) : id(id) , name(name) {}

};

int main()
{
    pair<School, string>school_desc({1, "1337"}, "school of programming in morocco");
    vector<pair<School, string>>schools;

    schools.push_back({School(2, "42"), "programming school"});
    schools.push_back({School(3, "21"), "programming school in russia"});
    
    cout << "id: "<< school_desc.first.id << endl;
    cout << "name: "<< school_desc.first.name << endl;
    cout << "desciption: "<< school_desc.second << endl;
    
    for (int i = 0; i < schools.size(); i++)
    {
        cout << "id: " << schools[i].first.id << "\t"
        << "name: " << schools[i].first.name << "\t"
        << "description: " << schools[i].second << endl;
    }
}