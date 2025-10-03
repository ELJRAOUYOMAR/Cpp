# include "replace.hpp"

int main(int ac, char **av)
{
    if (ac != 4)
    {
        cout << "Error: Invalid number of arguments." << endl;
        return 1;
    }
    
    string filename = av[1];
    string s1 = av[2];
    string s2 = av[3];
    string content;

    if (s1.empty())
        return cout << "Error: s1 couldn't be empty." << endl, 1;
    
    ifstream inputFile(filename.c_str());
    
    if (!inputFile)
        return cout << "Error: Couldn't open file " << filename << endl, 1;
    
    while (getline(inputFile, content))
    {
        size_t pos = 0;
        size_t lastPos = 0;
        string newline;
        while ((pos = content.find(s1, lastPos)) != string::npos)
        {
            // content.replace(pos, s1.length(), s2);
            newline.append(content, lastPos, pos - lastPos);
            newline.append(s2);
            lastPos = pos + s1.length();
        }
        newline.append(content, lastPos, content.length() - lastPos);
        content = newline;
        if (!inputFile.eof())
            content.append("\n");
        else
            break;
    }
    inputFile.close();
    ofstream outputFile((filename + ".replace").c_str());
    if (!outputFile)
        return cout << "Error: Couldn't create output file." << endl, 1;
    outputFile << content;
    outputFile.close();
    return 0;
}
