#include <iostream>
// #define PCRE2_STATIC
#define PCRE2_CODE_UNIT_WIDTH 8
#include "pcre2.h"
#include <vector>
#include <set>
#include <algorithm>
#include <fstream>

using namespace std;

#define PCRE2_CODE_UNIT_WIDTH 8

class DetectFunction {
public:
    virtual int scan(const string& text) const = 0;
};

int countMatchesWithPCRE2(const string& text, const char* pattern, uint32_t options = 0) {
    int errornumber;
    PCRE2_SIZE erroroffset;
    pcre2_code* re = pcre2_compile(
        (PCRE2_SPTR)pattern,
        PCRE2_ZERO_TERMINATED,
        options,
        &errornumber,
        &erroroffset,
        NULL);
    if (!re) return 0;

    pcre2_match_data* match_data = pcre2_match_data_create_from_pattern(re, NULL);
    size_t startOffset = 0;
    int count = 0;

    while (startOffset < text.size()) {
        int rc = pcre2_match(
            re,
            (PCRE2_SPTR)text.c_str(), text.size(),
            startOffset,
            0,
            match_data,
            NULL);

        if (rc < 0) break;

        PCRE2_SIZE* ovector = pcre2_get_ovector_pointer(match_data);
        count++;
        startOffset = (ovector[1] == startOffset) ? startOffset + 1 : ovector[1];
    }

    pcre2_match_data_free(match_data);
    pcre2_code_free(re);
    return count;
}

vector<string> findMatchesWithPCRE2(const string& text, const char* pattern, uint32_t options = 0) {
    vector<string> matches;
    int errornumber;
    PCRE2_SIZE erroroffset;
    pcre2_code* re = pcre2_compile((PCRE2_SPTR)pattern, PCRE2_ZERO_TERMINATED, options, &errornumber, &erroroffset, NULL);
    if (!re) return matches;

    pcre2_match_data* match_data = pcre2_match_data_create_from_pattern(re, NULL);
    size_t startOffset = 0;

    while (startOffset < text.size()) {
        int rc = pcre2_match(re, (PCRE2_SPTR)text.c_str(), text.size(), startOffset, 0, match_data, NULL);
        if (rc < 0) break;

        PCRE2_SIZE* ovector = pcre2_get_ovector_pointer(match_data);
        matches.emplace_back(text.substr(ovector[0], ovector[1] - ovector[0]));
        startOffset = (ovector[1] == startOffset) ? startOffset + 1 : ovector[1];
    }

    pcre2_match_data_free(match_data);
    pcre2_code_free(re);
    return matches;
}

vector<string> extractMatchesWithPCRE2(const string& subject, const char* pattern, uint32_t options) {
    vector<string> matches;

    int errornumber;
    PCRE2_SIZE erroroffset;
    pcre2_code* re = pcre2_compile(
        (PCRE2_SPTR)pattern,               // pattern
        PCRE2_ZERO_TERMINATED,            // length
        options,                          // options
        &errornumber, &erroroffset,       // for error reporting
        NULL);                            // use default compile context

    if (re == NULL) {
        return matches;
    }

    pcre2_match_data* match_data = pcre2_match_data_create_from_pattern(re, NULL);
    PCRE2_SIZE offset = 0;

    while (offset < subject.length()) {
        int rc = pcre2_match(
            re,
            (PCRE2_SPTR)subject.c_str(),
            subject.length(),
            offset,
            0,
            match_data,
            NULL);

        if (rc < 0) {
            break;  // no more matches
        }

        PCRE2_SIZE* ovector = pcre2_get_ovector_pointer(match_data);
        matches.emplace_back(subject.substr(ovector[0], ovector[1] - ovector[0]));

        // Advance to the end of this match
        offset = ovector[1];
    }

    pcre2_match_data_free(match_data);
    pcre2_code_free(re);

    return matches;
}

class Emails : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\\.[a-zA-Z0-9-.]+";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
    }
};



class CardNumbers : public DetectFunction {
public:
    CardNumbers() {
        loadBinsFromFile("CardBins.txt");
    }

    int scan(const string& text) const override {
        const char* pattern = "(?<=^|[-:,()=*\\s])(([0-9]{4}[ ][0-9]{4}[ ][0-9]{4}[ ][0-9]{4})|([0-9]{16}))(?=\\b)";
        auto matches = findMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);

        set<string> uniqueCards;
        for (const auto& match : matches) {
            string card = match;
            card.erase(remove(card.begin(), card.end(), ' '), card.end());
            card.erase(remove(card.begin(), card.end(), '-'), card.end());
            if (card != "0000000000000000" && isBinValid(card) && isCardValid(card)) {
                uniqueCards.insert(card);
            }
        }
        return uniqueCards.size();
    }

private:
    set<string> cardBins;

    void loadBinsFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "File can't be opened: " << filename << endl;
            return;
        }
        string bin;
        while (getline(file, bin)) {
            if (!bin.empty()) {
                cardBins.insert(bin);
            }
        }
        file.close();
    }

    bool isBinValid(const string& card) const {
        string bin = card.substr(0, 4);
        return cardBins.find(bin) != cardBins.end();
    }

    bool isCardValid(const string& card) const {
        int controlSum = 0;
        for (size_t i = 0; i < card.length(); ++i) {
            int digit = card[i] - '0';
            if (i % 2 == 0) {
                digit *= 2;
                if (digit > 9) digit -= 9;
            }
            controlSum += digit;
        }
        return controlSum % 10 == 0;
    }
};

class Phones : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=^|[-, ()=*])((\\+?7)|8)[ \\t\\-]?\\(?[489][0-9]{2}\\)?[ \\t\\-]?[0-9]{3}[ \\t\\-]?[0-9]{2}[ \\t\\-]?[0-9]{2}(?=\\W|$)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class CarNumbers : public DetectFunction {
public:
    int scan(const string& text) const override {
        // авекмнорстухАВЕКМНОРСТУХ
        const char* pattern = "(гос|номер|авто|рег).{0,15}([a-zA-ZА-Яа-я][ \\t]?[0-9]{3}[ \\t]?[a-zA-ZА-Яа-я]{2}[ \\t]?[0-9]{2,3})";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
    }
};

class SNILS : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=[-,()=*\\s]|^)[0-9]{3}[ -]?[0-9]{3}[ -]?[0-9]{3}[ -]?[0-9]{2}(?=\\b)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class INN : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=[-,()=*\\s]|^)[0-9]{12}(?=\\b)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class Passport : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=[-,()=*\\s]|^)[0-9]{4}[ \\t\\-]?[0-9]{6}(?=\\b)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class AccountNumber : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=\\D|^)40[0-9]{3}(810|840|978)[0-9]{12}(?=\\D|$)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class IP : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=^|\\s)((25[0-5]|(2[0-4]|1\\d|[1-9]|)\\d)\\.){3}(25[0-5]|(2[0-4]|1\\d|[1-9]|)\\d)(?=$|\\s)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};

class IPv6 : public DetectFunction {
public:
    int scan(const string& text) const override {
        const char* pattern = "(?<=^|\\s)(([0-9a-fA-F]{4}:){7}[0-9a-fA-F]{4})(?=$|\\s)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};


///////////////////////////////////////////////////////////////////////////////////////
// NEW LINES


class OMS : public DetectFunction {
// public:                  // Старая версия
//     int scan(const string& text) const override {
//         // const char* pattern = "(?<=\\D|^)(?<=\\b(омс|полис|страховка|страхование)\\b\\s)[0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}(?=\\D|$)";
//         const char* pattern = "\\b(омс|полис|страховка|страхование)\\b\\s*[:\\-]?\\s*[0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}(?=\\D|$)";

//         auto matches = findMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
//         int count = 0;
//         for (const auto& oms : matches) {
//             string digits;
//             for (char c : oms) {
//                 if (isdigit(c)) digits += c;
//             }
//             if (isOmsValid(digits)) count++;
//         }
//         return count;
//     }
public:                     // Новая версия считает даже если они написаны через запяую
    int scan(const string& text) const override {
        // Находим блок после ключевого слова
        const char* pattern = "(\\b(омс|полис|страховка|страхование)\\b\\s*[:\\-]?\\s*([0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}[ \\t-]*?[0-9]{4}[\\n,; ]*){1,})";

        // auto matches = extractMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
        auto blocks = extractMatchesWithPCRE2(text, pattern,
                                              PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);

        int count = 0;

        // В каждом найденном блоке ищем каждый ОМС отдельно
        const char* omsPattern = R"([0-9]{4}[ \t-]*[0-9]{4}[ \t-]*[0-9]{4}[ \t-]*[0-9]{4})";

        for (const auto& block : blocks) {
            auto omsMatches = extractMatchesWithPCRE2(block, omsPattern,
                                                      PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
            for (const auto& oms : omsMatches) {
                string digits;
                for (char c : oms) {
                    if (isdigit(static_cast<unsigned char>(c))) {
                        digits += c;
                    }
                }
                if (isOmsValid(digits)) {
                    count++;
                }
            }
        }

        return count;
    }

private:
    bool isOmsValid(const string& oms) const {
        if (oms.size() < 2) return false;
        int key = oms.back() - '0';
        vector<char> odd, even;
        for (int i = (int)oms.size() - 2, idx = 0; i >= 0; --i, ++idx) {
            ((idx % 2 == 0) ? odd : even).push_back(oms[i]);
        }
        string rightStr;
        for (char c : odd) rightStr += c;
        int right = stoi(rightStr) * 2;
        int sum = 0;
        for (char c : even) sum += c - '0';
        for (char c : to_string(right)) sum += c - '0';
        int checker = (10 - sum % 10) % 10;
        return checker == key;
    }
};

class Address : public DetectFunction {     // правильно, работает
public:
    int scan(const string& text) const override {
        const char* pattern = "(г\\.|р-н|обл\\.|ул\\.|гор\\.).{4,70}(д\\.|дом)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
    }
};

class BlackList : public DetectFunction {  // поправлена, работает
public:
    int scan(const string& text) const override {
        const char* pattern = "(\\.|\\s|^)(БЕЗОПАСНОСТ|ВНУТРИБАНК|ФСБ|ФЕДЕРАЛ|ФСО|РАЗВЕДК|НАЦИОНАЛЬН|ГВАРДИ|МИНИСТЕРСТВО|МВД|ОБОРОН|МЧС|ПРЕМЬЕР|VIP|МВС|МВК|СКУД|ИНКАССАЦИЯ|ГОСУДАРСТВ)(.|\\s|$)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
    }
};

class ValuableInfo : public DetectFunction {  // поправлена, работает
public:
    int scan(const string& text) const override {
        const char* pattern = "(\\.|\\s|^)(СЕКРЕТ|КОНФИДЕНЦИАЛЬН|КОМПЕНСАЦ|КОММЕРЧ|ТАЙН|КЛЮЧ|ШИФР|PIN|SECRET|PRIVACY|PRIVATE|ДЕТАЛИ ПЛАТЕЖА|НАЗНАЧЕНИЕ ПЛАТЕЖА|DETAILS OF PAYMENT|PAYMENT DETAILS)(.|\\s|$)";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
    }
};

// class Login : public DetectFunction {    // Считает Login: admin123 admin124 за 1 логин
// public:
//     int scan(const string& text) const override {
//         // const char* pattern = "(логин|login)(:|\\s)[\\r\\n\\s]*[a-z0-9_-]\\S{3,25}";
//         const char* pattern = "((логин|login)(:|\\s)[\\r\\n\\s]*[a-z0-9_-]{4,26})";
//         return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
//     }
// };

class Login : public DetectFunction {           // Считает Login: admin123 admin124 за 2 логина, возможно неточности в большую сторону но как минимум одно найдет
public:
    int scan(const string& text) const override {
        // Найдём "Login:" с последующим блоком логинов (можно с \n)
        const char* blockPattern = "((логин(ы)?|login(s)?)(:|\\s)[\\r\\n\\s]*([a-z0-9_-]{4,26}([\\r\\n\\s]+[a-z0-9_-]{4,26})*))";

        vector<string> blocks = extractMatchesWithPCRE2(text, blockPattern, PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP | PCRE2_MULTILINE);

        int count = 0;
        for (const string& block : blocks) {
            // Извлекаем каждый логин в блоке
            const char* loginPattern = "([a-z0-9_-]{4,26})";
            count += extractMatchesWithPCRE2(block, loginPattern, PCRE2_UTF).size();
        }
        return count;
    }
};

// class Password : public DetectFunction {    
// public:
//     int scan(const string& text) const override {
//         const char* pattern = "((password|пароль)\\s((?=.*[A-Z])(?=.*[a-z])(?=.*[0-9])(?=.*[!@$}{'?;,:=+_\\-]*))\\S{3,25})|((password|пароль):\\s?\\S{3,25})";
//         return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
//     }
// };

class Password : public DetectFunction {        // Аналогично новому логину
public:
    int scan(const std::string& text) const override {
        // Ищем блоки после password: или пароль:
        const char* blockPattern = R"((password(s)?|парол[ьи]|pass(es)?)(:|\s)[\r\n\s]*([\S]{4,26}([\r\n\s]+[\S]{8,64})*))";

        std::vector<std::string> blocks = extractMatchesWithPCRE2(text, blockPattern, PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP | PCRE2_MULTILINE);

        int count = 0;
        for (const std::string& block : blocks) {
            // Извлекаем все потенциальные пароли из блока — минимум 4 непробельных символа
            const char* passwordPattern = R"([\S]{8,64})";
            count += extractMatchesWithPCRE2(block, passwordPattern, PCRE2_UTF).size();
        }

        return count;
    }
};

// class CVV : public DetectFunction {      // старая версия
// public:
//     int scan(const string& text) const override {
//         // const char* pattern = "(\\.|\\s|^)(cvc|cvv|cav|cvc2|cvv2|cav2)(:|\\s|:\\s)[0-9]{3}(.|\\s|$)";
//         const char* pattern = R"((?i)\b(cvc2?|cvv2?|cav2?)\b\s*:?[-\s]*(\d{3})(?:(?:[,;\s]+)(\d{3})){0,})";

//         return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP);
//     }
// };

class CVV : public DetectFunction {     // новая версия считает если они записаны через запятую после слова-триггера
public:
    int scan(const string& text) const override {
        const char* blockPattern = "((?i)\\b(cvc2?|cvv2?|cav2?)\\b\\s*:?([^\\n\\r]+))";
        int total = 0;

        pcre2_code* re;
        PCRE2_SIZE erroffset;
        int errorcode;

        re = pcre2_compile(
            (PCRE2_SPTR)blockPattern, PCRE2_ZERO_TERMINATED,
            PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP,
            &errorcode, &erroffset, nullptr
        );
        if (!re) return 0;

        pcre2_match_data* match_data = pcre2_match_data_create_from_pattern(re, nullptr);
        PCRE2_SIZE* ovector;

        size_t offset = 0;
        while (offset < text.length()) {
            int rc = pcre2_match(
                re,
                (PCRE2_SPTR)text.c_str(), text.length(),
                offset, 0, match_data, nullptr
            );
            if (rc < 0) break;

            ovector = pcre2_get_ovector_pointer(match_data);
            string afterKeyword = text.substr(ovector[2], ovector[3] - ovector[2]);

            // Теперь ищем все \d{3} в afterKeyword
            regex digitPattern("(\\b\\d{3}\\b)");
            total += distance(
                sregex_iterator(afterKeyword.begin(), afterKeyword.end(), digitPattern),
                sregex_iterator()
            );

            offset = ovector[1];
        }

        pcre2_match_data_free(match_data);
        pcre2_code_free(re);
        return total;
    }
};


class Name : public DetectFunction {        // измененная, более полная версия, проверено
public:
    int scan(const string& text) const override {
        // const char* pattern = "(^|\\s|\\.)((([А-ЯЁ][а-яё]+\\s)([А-ЯЁ][а-яё]+[ая]\\s)([А-ЯЁ][а-яё]+на))|(([А-ЯЁ][а-яё]+\\s)([А-ЯЁ][а-яё]+[^ая]\\s)([А-ЯЁ][а-яё]+(ич|ь))))($|\\W|\\s)";    // старая версия    

        const char* pattern = "((^|\\s|\\.|\\)|\\-)(([А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+(ич|на|вна))|([А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+(ич|на|вна)\\s[А-ЯЁ][а-яё]+)|([А-ЯЁ][а-яё]+\\s[А-ЯЁ]\\.\\s?[А-ЯЁ]\\.)|([А-ЯЁ]\\.\\s?[А-ЯЁ]\\.\\s[А-ЯЁ][а-яё]+))($|\\W))";
        return countMatchesWithPCRE2(text, pattern, PCRE2_MULTILINE | PCRE2_UTF | PCRE2_UCP);
    }
};
