---
title: "c++"
format: html
editor: visual
---

The libraries needed

```{Rcpp}
#include <iostream>
#include <fstream>
#include <string>

#include <sstream> //optionally
```

#### Open file

```{Rcpp}
    ifstream file("example.txt");

    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }
```

## Read from a file

#### 1. Char by char // get(ch)

```{Rcpp}
    string content;
    char ch;

    while (file.get(ch)) {
        content += ch;
    }
```

#### 2. Line by line // getline(file, line)

```{Rcpp}
using namespace std;

int main() {
    string line;

    while (getline(file, line)) { 
        cout << line << endl;
    }

    file.close();

    return 0;
}
```

#### 3. The whole text at once // stringstream + file.rdbuf()

```{Rcpp}

stringstream buffer;

buffer << file.rdbuf();


string content = buffer.str();

cout << content << endl;
```

## Raw strings
In C++, a raw string is a string literal in which escape sequences (like \n, \t, \\) are treated as normal characters rather than being interpreted.

```{Rcpp}
string s = R"(Hello\nWorld)";
cout << s;

// Hello\nWorld
```

## Search with regular expressions #include <regex>
In C++, you can use std::regex to search inside a string, match a pattern, and extract specific parts of the matched text.

The most useful functions are:
- regex_search() – searches for a pattern anywhere in a string.
- regex_match() – checks whether the entire string matches a pattern.
- smatch – stores the matched results and captured groups.
- match[i].position() – gives the position where a match or captured group starts.


#### 1. Search for a pattern (finds only the first one)
```{Rcpp}
int main() {
    string s = "My age is 25 and my height is 180";

    regex pattern(R"(\d+)");

    smatch match;

    if (regex_search(s, match, pattern)) {
        cout << "Matched: " << match.str() << endl;
        cout << "Position: " << match.position() << endl;
    }
}

// Matched: 25
// Position: 10
```

#### 2. Search using groups (finds only the first one)
```{Rcpp}
string s = "Name: John, Age: 25";

regex pattern(R"(Name: (\w+), Age: (\d+))");

smatch match;

if (regex_search(s, match, pattern)) {
    cout << match[0] << endl; // Full match
    cout << match[1] << endl; // John
    cout << match[2] << endl; // 25

    cout << match.position(1) << endl; // Position of John
    cout << match.position(2) << endl; // Position of 25
}
```

#### 3. Iterators to extract every match
```{Rcpp}
string s = "10 apples, 20 oranges, 30 bananas";

regex pattern(R"(\d+)");

sregex_iterator begin(s.begin(), s.end(), pattern);
sregex_iterator end;

for (auto it = begin; it != end; ++it) {
    cout << "Value: " << it->str()
         << ", Position: " << it->position() << endl;
}
```

