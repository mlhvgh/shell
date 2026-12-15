#include <iostream>

#define MAX_TOKENS 64

struct {
    const char * s;
    int len;
}tokens[MAX_TOKENS];

void tokenize(const char * s) // c-styled string, \0-ended
{
    int id{0};
    while(id < MAX_TOKENS)
    {
        while(*s == ' ') {s++; continue;}
        if(*s == 0) break;
        const char *p = s;
        //if(*s == '\'') quote^=static_cast<bool>(1);
        while(*p != ' ' && *p) {p++; continue;}

        tokens[id++] = {s,static_cast<int>(p-s)};

        s = p;
    }
}

int main()
{
    const char * s = "  this       'is    a  simple'                  text";
    std::cout << "text: " << s << '\n';

    tokenize(s);

    int i{0};
    while(i<64)
    {
        if(tokens[i].s == nullptr) break;

        std::cout << '[' << i << ']' << ':' << std::string_view(tokens[i].s,tokens[i].len) << '\n';
        i++;
    }
    return 0;
}