/*Строка состоит не менее чем из двух слов. Преобразовать её по
следующему правилу: найти первое из самых длинных и последнее из самых
коротких слов и поменять их местами. Количество пробелов между словами
должно сохраниться.*/




#include <iostream>
#include <cstring>
#include <cstdlib>



struct Word
{
    int start;
    int length;
    Word(int s = 0, int l = 0) : start(s), length(l) {}
};

void readLine(const char* msg, char* buf, int size) {
    std::cout << msg;
    if (!std::cin.getline(buf, size)){
        std::cout << "Large string or input error!";
        std::exit(1);
    };
    
}

int findWords(const char* src, const char* delims, Word& longest, Word& shortest){
    char temp[301];
    int counter = 0;
    strcpy(temp, src);
    char* token = strtok(temp, delims);
    if (token == nullptr) {
        std::cout << "String is empty or contains delimiters only!";
        std::exit(1);
    }
    
    while (token != nullptr){
        size_t tokenLen = strlen(token);
        if (tokenLen > longest.length) {
            longest.start = token - temp;
            longest.length = tokenLen;

        }
        if (tokenLen <= shortest.length) {
            shortest.start = token - temp;
            shortest.length = tokenLen;
        }
        token = strtok(nullptr, delims);
        
        ++counter;
        
    }
    
    return counter;
}

void buildResult(const char* src, char* dst, const Word& a, const Word& b){
    int firstSegLen = -1, thirdSeglen = -1, fifthSegLen = -1;
    int stringLen = strlen(src);
    const Word& left = (a.start < b.start) ? a : b;
    const Word& right = (a.start < b.start) ? b : a;

    firstSegLen = left.start;
    thirdSeglen = right.start - (left.start + left.length);
    fifthSegLen = stringLen - (right.start + right.length);

    int pos = 0;
    strncpy(dst, src, firstSegLen);
    pos += firstSegLen;
    strncpy(dst + pos, src + right.start, right.length);
    pos += right.length;
    strncpy(dst + pos, src + left.start + left.length, thirdSeglen);
    pos += thirdSeglen;
    strncpy(dst + pos, src + left.start, left.length);
    pos += left.length;
    strncpy(dst + pos, src + right.start + right.length, fifthSegLen);
    pos += fifthSegLen;
    dst[pos] = '\0';
    
    return;
}

void printString(const char* src){
    for (size_t i = 0; i < strlen(src); ++i){
        std::cout << src[i];
    }
    std::cout << std::endl;
}

int main(){
    char text[301];
    char delims[50];
    char result[301];

    readLine("Input delimiters: ", delims, 50);
    readLine("Input string: ", text, 301);

    Word longest(0, 0);
    Word shortest(0, 301);

    
    if (findWords(text, delims, longest, shortest) <= 1) {
        std::cout << "There is only 1 word in string!";
        std::exit(1);
    }

    buildResult(text, result, longest, shortest);
    printString(result);

    return 0;




}
