#include <iostream>
#include <fstream>
#include <string>

using namespace std;

bool FileExists(const char* fname);
void PrintTXT(const char* fname);
bool IncludeChar(const char* fname, const char c);
bool HasAllLetters(const char* fname);

int main()
{
    char fname[100];
    cout << "enter file name: "; cin >> fname;

    if (!FileExists(fname))
    {
        cerr << "file \"" << fname << "\" not found" << endl;
        return 1;
    }

    PrintTXT(fname);

    if (HasAllLetters(fname))
        cout << "the file contains all letters of \"while\"" << endl;
    else
        cout << "the file does not contain all letters of \"while\"" << endl;

    return 0;
}

bool FileExists(const char* fname)
{
    ifstream fin(fname);
    return fin.is_open();
}

void PrintTXT(const char* fname)
{
    ifstream fin(fname);
    string s;
    while (getline(fin, s))
        cout << s << endl;
    cout << endl;
}

bool IncludeChar(const char* fname, const char c)
{
    ifstream fin(fname);
    string s;
    while (getline(fin, s))
        if (s.find(c) != string::npos)
            return true;
    return false;
}

bool HasAllLetters(const char* fname)
{
    const char* letters = "while";
    for (int i = 0; letters[i] != '\0'; i++)
        if (!IncludeChar(fname, letters[i]))
            return false;
    return true;
}