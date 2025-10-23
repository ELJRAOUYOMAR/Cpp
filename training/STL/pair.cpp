#include <iostream>
#include <utility> // for std::pair
#include <vector>
using namespace std;


int main()
{
    pair<std::string, int> student;
    // vector<student> students; // false
    vector<pair<string, int>> students;
    // nested pair 
    pair<string, pair<int, string>> thing("something", {12, "something in nested pair"});
    string name;
    int score;

    student.first = "Anwar";
    student.second = 15;
    cout << "name: " << student.first << " score: " << student.second << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << "Enter the name" << endl;
        cin >> name;
        cout << "Enter his score" << endl;
        cin >> score;

        students.push_back(make_pair(name, score));
        // OR
        // students.push_back({name, score});
    }
    cout << "students:" << endl;
    for (int i = 0; i < students.size(); i++)
    {
        cout << "name: " << students[i].first
             << " score: " << students[i].second 
             << endl;
    }

    cout << "#############\n";
    // array of pair
    pair<int, string> Pair[3] = {{1,"hello"},{2, "hi"}};
    Pair[2] = make_pair(3, "Bonjour");
    for (int i = 0; i< sizeof(Pair) / sizeof(Pair[0]); i++)
        cout << Pair[i].first << "   " << Pair[i].second << " \n";
    
    cout << "##########  nested pair  ###########\n";
    cout << "the first element " << thing.first << endl;
    cout << "the first elements in nested pair " << thing.second.first << endl;
    cout << "the second elements in nested pair " << thing.second.second << endl;

    return 0;
}