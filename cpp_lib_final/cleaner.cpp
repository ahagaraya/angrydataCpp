// #include <iostream>
// #include <regex>
// #include <string>

// using namespace std;

// class Cleaner {
// // This class is responsible for cleaning documents text
// public:
//     // delete all junk from text
//     static string delGarbageCharacters(const string& text) {
//         regex patternTags("<[^>]*?>");
//         regex pattern("([^а-яА-Яa-zA-Z@,.:0-9- ()*=+])|(nbsp)|(quot)");
//         string cleanedText = regex_replace(text, patternTags, "  ");
//         cleanedText = regex_replace(cleanedText, pattern, "  ");
//         return cleanedText;
//     }

//     // normalize spaces
//     static string delExtraSpaces(const string& text) {
//         regex pattern("\\s{3,}");
//         return regex_replace(text, pattern, "  ");
//     }

//     // getValue cleaned text
//     static string cleanText(const string& text) {
//         string cleanedText = delExtraSpaces(delGarbageCharacters(text));
//         cleanedText.erase(0, cleanedText.find_first_not_of(' '));
//         cleanedText.erase(cleanedText.find_last_not_of(' ') + 1);
//         return cleanedText;
//     }
// };

// // int main() {
// //     string text = "<html>  Some text with   extra spaces and nbsp &quot; </html>";
// //     string cleanedText = Cleaner::cleanText(text);
// //     cout << "Was:\t" << text << endl;
// //     cout << "Now:\t" << cleanedText << endl;
// //     return 0;
// // }




#include <iostream>
#include <regex>
#include <string>
#include <locale>
#include <codecvt>

using namespace std;

class Cleaner {
public:
    static wstring delGarbageCharacters(const wstring& text) {
        wregex patternTags(L"<[^>]*?>");
        wregex pattern(L"([^а-яёЁА-Яa-zA-Z@,.:0-9\\- ()*=+])|(nbsp)|(quot)");
        wstring cleanedText = regex_replace(text, patternTags, L"  ");
        cleanedText = regex_replace(cleanedText, pattern, L"  ");
        return cleanedText;
    }

    static wstring delExtraSpaces(const wstring& text) {
        wregex pattern(L"\\s{3,}");
        return regex_replace(text, pattern, L"  ");
    }

    static wstring cleanText(const wstring& text) {
        wstring cleanedText = delExtraSpaces(delGarbageCharacters(text));
        cleanedText.erase(0, cleanedText.find_first_not_of(L' '));
        cleanedText.erase(cleanedText.find_last_not_of(L' ') + 1);
        return cleanedText;
    }

    static string cleanTextUTF8(const string& utf8Text) {
        wstring_convert<codecvt_utf8_utf16<wchar_t>> converter;
        wstring wideText = converter.from_bytes(utf8Text);
        wstring cleanedWide = cleanText(wideText);
        return converter.to_bytes(cleanedWide);
    }
};
