//1. Строка состоит из слов, разделённых знаками препинания. Найти все
//самые длинные слова-палиндромы и занести их в новую строку, разделяя
//запятой.

#include <iostream>
#include <string>

bool checkPalindrome(std::string& word) {
    for (size_t i = 0; i < word.size() / 2; ++i){
        if (word[i] != word[word.size() - i - 1]){
            return false;
        }
    }
    return true;
}
int main(){
    std::string line;
    std::cout << "Enter line: ";
    std::getline(std::cin, line);

    std::string delims;
    std::cout << "Enter delimiters: ";
    std::getline(std::cin, delims);
    
    std::string result;
    size_t start = line.find_first_not_of(delims);
    size_t maxLen = 0;
    while (start != std::string::npos) {
        size_t end = line.find_first_of(delims, start);
        std::string word = line.substr(start, end - start);

        if (checkPalindrome(word)) {
            if (maxLen < word.size()) {
            result.clear();
            maxLen = word.size();
        }
            if (maxLen == word.size()){
                if (!result.empty()){
                    result += ',';
                }
                result += word;
            }
            
            
        }
        
        start = line.find_first_not_of(delims, end);
    }

    if (!result.empty()){
        std::cout << result;
    }
    else {
        std::cout << "Line has no palyndromes!";
    }

    return 0;
}