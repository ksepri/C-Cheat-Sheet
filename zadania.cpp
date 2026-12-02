#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <regex>
using namespace std;
/*Funkcja powinna otworzyć wskazany plik, odczytać jego zawartość i znaleźć w nim pierwsze oraz ostatnie wystąpienie podanego ciągu znaków. 
Funkcja ma zwracać liczbę znalezionych wystąpień (0,1 lub 2) rzeczonego  ciągu znaków.*/
void szukanie_w_pliku(string plik, string sciezka=".");

/*Proszę napisać kod, który w oparciu o ASCII będzie w przekazanym tekście zamieniał pierwszą literę każdego słowa na wielką 
a pozostałe (litery każdego słowa) na małe, usuwał znaki interpunkcyjne z wyjątkiem przecinka oraz białe znaki z wyjątkiem spacji,
dopóki nie dojdzie do ostatniej litery. Przed pierwszą oraz po ostatniej literze całego tekstu należy usuwać wszystko. 
Kod ma działać i dla typu string i dla napisów w stylu języka C.*/
void zamien();

int main()
{
	string file = "dane.txt";
	//szukanie_w_pliku(file);
	zamien();
}

void zamien() {
	string content = "doanfowj42j r fv 823 z,.zP['\":KNBFFTick";
	regex pattern(R"([\b\w+\b ,])");
	sregex_iterator begin(content.begin(), content.end(), pattern);
	sregex_iterator end;

	string new_content = "";

	for (auto it = begin; it != end; it++) {
		new_content += it->str();
	}
	cout << new_content << endl;

	regex pattern2(R"((\b\w+\b)(,)*( )*)");
	sregex_iterator begin2(new_content.begin(), new_content.end(), pattern2);
	sregex_iterator end2;
	string new_new_content = "";
	for (auto it = begin2; it != end2; it++) {
		string word = (*it)[1].str();
		cout << "word: " << word << endl;
		string new_word = "";
		for (int i = 0; i < word.length(); i++) {

			char c = word[i];

			if (i == 0) {
				if (c >= 'a' && c <= 'z')
					c = c - 'a' + 'A';
			}
			else {
				if (c >= 'A' && c <= 'Z')
					c = c - 'A' + 'a';
			}

			new_word += c;
		}
		new_new_content += new_word + (*it)[2].str() + (*it)[3].str();
	}
	cout << new_new_content;
}


void szukanie_w_pliku(string plik, string sciezka)
{
	string file_path = sciezka + "/" + plik;
	ifstream file(file_path);

	if (!file.is_open()) {
		cout << "errror";
		return;
	}
	stringstream bufer;
	bufer << file.rdbuf();
	string content = bufer.str();

	regex pattern(R"((abc){2})");
	sregex_iterator it(content.begin(), content.end(), pattern);
	sregex_iterator end;

	int count = 0;
	int firstpos = -1;
	int lastpos = -1;
	for (auto iter = it; iter != end; iter++) {
		if (!count) {
			firstpos = iter->position();
		}
		lastpos = iter->position();
		count++;
	}

	cout << "first occur: " << firstpos << endl;
	cout << count;
	cout << "last pos: " << lastpos;

	file.close();
}

