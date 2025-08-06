#ifndef EXPORTED_H
#define EXPORTED_H

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

extern "C" {
    EXPORT char* clean_text(const char* input);
    EXPORT void free_string(char* ptr);

    EXPORT int detect_emails(const char* input);
    EXPORT int detect_cards(const char* input);
    EXPORT int detect_phones(const char* input);
    EXPORT int detect_snils(const char* input);
    EXPORT int detect_inn(const char* input);
    EXPORT int detect_ip(const char* input);
    EXPORT int detect_ipv6(const char* input);
    EXPORT int detect_passport(const char* input);
    EXPORT int detect_account(const char* input);
    EXPORT int detect_car_number(const char* input);

    //////////////////////////////////////////////////////////
    // NEW LINES

    EXPORT int detect_oms(const char* input);
    EXPORT int detect_address(const char* input);
    EXPORT int detect_black_list(const char* input);
    EXPORT int detect_valuable_info(const char* input);
    EXPORT int detect_login(const char* input);
    EXPORT int detect_password(const char* input);
    EXPORT int detect_cvv(const char* input);
    EXPORT int detect_name(const char* input);
}

#endif
