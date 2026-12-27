//Строки текстового файла input.txt состоят из слов, разделенных одним  или
//несколькими пробелами. Перед первым, а также после последнего слова
//строки пробелы могут отсутствовать. Требуется на основе исходного файла
//построить предметный указатель и вывести его в файл output.txt. Каждая 
//строка предметного указателя содержит слово и номера строк текстового 
//файла, в которых это слово встречается, разделенные одним пробелом. 
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

struct Entry {
    std::string word;
    int* lines;
    int count;
};

void addWord(Entry* entries, int& size, const std::string& word, int lineNum, int lineCount) {
    for (size_t i = 0; i < size; ++i) {
        if (word == entries[i].word) {
            int& count = entries[i].count;
            if (entries[i].lines[count-1] != lineNum) {
                entries[i].lines[count] = lineNum;
                ++count;
            }
            return;
        }
    }
    entries[size].word = word;
    entries[size].lines = new int[lineCount];
    entries[size].lines[0] = lineNum;
    entries[size].count = 1;
    ++size;
    
}

int main(){
    std::ifstream fin("input.txt");
    
    std::string line;
    std::string word;
    int lineCount = 0;
    int totalWords;

    if (!fin) {
        std::cout << "Unable to open file!";
        return 1;
    }

    while (std::getline(fin, line)){
        ++lineCount;
        std::istringstream words(line);
        while (words >> word) {
            ++totalWords;
        }
    }

    fin.clear();
    fin.seekg(0);

    Entry* entries = new Entry[totalWords];
    int size = 0;
    int lineNum = 0;

    while (std::getline(fin, line)) {
        ++lineNum;

        std::istringstream words(line);
        
        while (words >> word){
            addWord(entries, size, word, lineNum, lineCount);
        }
        
    }
    fin.close();

    std::ofstream fout("output.txt");
    for (size_t i = 0; i < size; ++i){
        fout << entries[i].word;
            for (size_t j = 0; j < entries[i].count; ++j)
            {
                fout << ' ' << entries[i].lines[j];
            }
        fout << '\n';
            
    }


    return 0;
}