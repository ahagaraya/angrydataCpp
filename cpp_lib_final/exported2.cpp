#include "exported2.h"
#include "cleaner.cpp"
#include "DetectFunctionWithPCRE2.cpp"
#include <cstring>
#include <string>
#include <cstdlib>

// extern "C" {

// char* clean_text(const char* input) {
//     std::string in(input);
//     std::string result = Cleaner::cleanText(in);

//     char* output = (char*)malloc(result.size() + 1);
//     if (output) {
//         std::memcpy(output, result.c_str(), result.size() + 1);
//     }
//     return output;
// }

extern "C" __declspec(dllexport)
const char* cleanText(const char* input) {
    static std::string result = Cleaner::cleanTextUTF8(std::string(input));
    return result.c_str();
}

void free_string(char* ptr) {
    free(ptr);
}

int detect_emails(const char* input) {
    Emails detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_cards(const char* input) {
    CardNumbers detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_phones(const char* input) {
    Phones detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_snils(const char* input) {
    SNILS detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_inn(const char* input) {
    INN detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_ip(const char* input) {
    IP detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_ipv6(const char* input) {
    IPv6 detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_passport(const char* input) {
    Passport detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_account(const char* input) {
    AccountNumber detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_car_number(const char* input) {
    CarNumbers detector;
    std::string text(input);
    return detector.scan(text);
}

//////////////////////////////////////////////////////////
// NEW LINES

int detect_oms(const char* input) {
    OMS detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_address(const char* input) {
    Address detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_black_list(const char* input) {
    BlackList detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_valuable_info(const char* input) {
    ValuableInfo detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_login(const char* input) {
    Login detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_password(const char* input) {
    Password detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_cvv(const char* input) {
    CVV detector;
    std::string text(input);
    return detector.scan(text);
}

int detect_name(const char* input) {
    Name detector;
    std::string text(input);
    return detector.scan(text);
}


// }