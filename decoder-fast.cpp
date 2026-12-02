#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Entry {
    const char* key;
    const char* code;
};

static const std::vector<Entry>& get_entries() {
    static const std::vector<Entry> entries = {
        {"A", "1 1 1"},
        {"B", "1 1 2"},
        {"C", "1 1 3"},
        {"D", "1 1 4"},
        {"E", "1 1 5"},
        {"F", "1 1 6"},
        {"G", "1 1 7"},
        {"H", "1 1 8"},
        {"I", "1 1 9"},
        {"J", "1 2 1"},
        {"K", "1 2 2"},
        {"L", "1 2 3"},
        {"M", "1 2 4"},
        {"N", "1 2 5"},
        {"O", "1 2 6"},
        {"P", "1 2 7"},
        {"Q", "1 2 8"},
        {"R", "1 2 9"},
        {"S", "1 3 1"},
        {"T", "1 3 2"},
        {"U", "1 3 3"},
        {"V", "1 3 4"},
        {"W", "1 3 5"},
        {"X", "1 3 6"},
        {"Y", "1 3 7"},
        {"Z", "1 3 8"},
        {"+", "2 1 1"},
        {"-", "2 1 2"},
        {"x", "2 1 3"},
        {"\xC3\xB7", "2 1 4"},         // ÷
        {"\xE2\x88\x9A", "2 1 5"},     // √
        {"<", "2 1 6"},
        {">", "2 1 7"},
        {"=", "2 1 8"},
        {"\xE2\x89\xA0", "2 1 9"},     // ≠
        {"\xE2\x89\x88", "2 2 1"},     // ≈
        {"\xCF\x80", "2 2 2"},         // π
        {"/", "2 2 3"},
        {"\xE2\x89\xA4", "2 2 5"},     // ≤
        {"\xE2\x89\xA5", "2 2 6"},     // ≥
        {"\xE2\x96\xA1", "2 2 7"},     // □
        {"\xE2\x96\xB3", "2 2 8"},     // △
        {"\xE2\x97\x8B", "2 2 9"},     // ○
        {"1", "3 1 1"},
        {"2", "3 1 2"},
        {"3", "3 1 3"},
        {"4", "3 1 4"},
        {"5", "3 1 5"},
        {"6", "3 1 6"},
        {"7", "3 1 7"},
        {"8", "3 1 8"},
        {"9", "3 1 9"},
        {"0", "3 2 1"},
        {".", "3 5 1"},
        {":", "3 5 2"},
        {"!", "4 1 1"},
        {"?", "4 1 2"},
        {"*", "4 1 3"},
        {"|", "4 1 5"},
        {"\"", "4 1 6"},
        {"//", "4 1 7"},
        {"'", "4 1 8"},
        {"\\", "4 1 9"},
        {"\xE2\x98\x92", "4 2 1"},     // ☒
        {"[NEST]", "4 2 2"},
        {"\xE2\x98\x86", "4 2 6"},     // ☆
        {"#", "6 1 1"},
        {";", "6 1 3"},
        {"(", "6 1 5"},
        {")", "6 1 6"},
        {"{", "6 1 7"},
        {"}", "6 1 8"},
        {"[", "6 1 9"},
        {"]", "6 2 1"},
        {" ", "10"},
        {"\t", "10 10"},
        {"\n", "10 10 10"},
        {"Hello", "7 1 1"},
        {"Hi", "7 1 2"},
        {"What?", "7 1 3"},
        {"NVM", "7 1 4"},
        {"Why", "7 1 5"},
        {"GGs", "7 1 6"},
        {"Nah", "7 1 7"},
        {"Yes", "7 1 8"},
        {"No", "7 1 9"},
        {"OK", "7 2 1"},
        {"Fine", "7 2 2"},
        {"Never", "7 2 3"},
        {"WT?", "7 2 4"},
        {"Hmm", "7 2 5"},
        {"\xE2\x98\xBA", "7 2 6"},     // ☺
        {"\xE2\x99\x81", "7 2 7"},     // ☹
        {"\xF0\x9F\x98\x90", "7 2 8"}, // 😐
        {"\xF0\x9F\x98\x9E", "7 2 9"}, // 😞
        {"\xF0\x9F\x98\x92", "7 3 1"}, // 😒
        {"\xF0\x9F\x98\x8F", "7 3 2"}, // 😏
        {"Np", "7 3 3"},
    };
    return entries;
}

static std::string to_upper_ascii(const std::string& input) {
    std::string out = input;
    for (unsigned char& ch : out) {
        ch = static_cast<unsigned char>(std::toupper(ch));
    }
    return out;
}

static const std::unordered_map<std::string, std::string>& encode_map() {
    static const std::unordered_map<std::string, std::string> map = []() {
        std::unordered_map<std::string, std::string> m;
        for (const auto& e : get_entries()) {
            m[e.key] = e.code;
        }
        return m;
    }();
    return map;
}

static const std::unordered_map<std::string, std::string>& decode_map() {
    static const std::unordered_map<std::string, std::string> map = []() {
        std::unordered_map<std::string, std::string> m;
        for (const auto& e : get_entries()) {
            // Keep first symbol/word mapped to a given code sequence
            if (m.find(e.code) == m.end()) {
                m[e.code] = e.key;
            }
        }
        return m;
    }();
    return map;
}

std::string encode_text(const std::string& raw_message, bool* out_corrupt = nullptr) {
    const auto& map = encode_map();
    std::string upper = to_upper_ascii(raw_message);
    std::vector<std::string> tokens;
    bool corrupt = false;

    for (size_t i = 0; i < upper.size(); ) {
        unsigned char c = static_cast<unsigned char>(upper[i]);
        size_t char_len = 1;
        if ((c & 0xE0) == 0xC0 && i + 1 < upper.size()) char_len = 2;
        else if ((c & 0xF0) == 0xE0 && i + 2 < upper.size()) char_len = 3;
        else if ((c & 0xF8) == 0xF0 && i + 3 < upper.size()) char_len = 4;

        std::string piece = upper.substr(i, char_len);
        auto it = map.find(piece);
        if (it != map.end()) {
            tokens.push_back(it->second);
        } else {
            corrupt = true;
        }
        i += char_len;
    }

    if (out_corrupt) {
        *out_corrupt = corrupt;
    }

    std::string joined;
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i > 0) joined += " ";
        joined += tokens[i];
    }
    return joined;
}

std::string decode_codes(const std::string& encoded_input, bool* out_corrupt = nullptr) {
    const auto& map = decode_map();
    std::istringstream iss(encoded_input);
    std::vector<std::string> nums;
    std::string tok;
    while (iss >> tok) {
        nums.push_back(tok);
    }

    std::string decoded;
    bool corrupt = false;
    size_t i = 0;

    while (i < nums.size()) {
        bool matched = false;
        size_t max_len = (nums.size() - i >= 3) ? 3 : (nums.size() - i);

        for (size_t len = max_len; len >= 1; --len) {
            std::string seq;
            for (size_t k = 0; k < len; ++k) {
                if (k > 0) seq += " ";
                seq += nums[i + k];
            }
            auto it = map.find(seq);
            if (it != map.end()) {
                decoded += it->second;
                i += len;
                matched = true;
                break;
            }
        }

        if (!matched) {
            corrupt = true;
            ++i;
        }
    }

    if (out_corrupt) {
        *out_corrupt = corrupt;
    }
    return decoded;
}

#ifndef BUILDING_ANDROID_JNI
int main() {
    while (true) {
        std::cout << "Mode (E = encode, D = decode, Q = quit): ";
        std::string mode;
        if (!(std::cin >> mode)) break;
        std::string upper_mode = to_upper_ascii(mode);
        if (upper_mode == "Q" || upper_mode == "EXIT") break;

        std::cin.ignore(); // consume trailing newline
        std::string line;
        std::cout << "Enter text/codes: ";
        if (!std::getline(std::cin, line)) break;

        bool corrupt = false;
        if (upper_mode == "E") {
            std::string out = encode_text(line, &corrupt);
            std::cout << out << "\n";
        } else if (upper_mode == "D") {
            std::string out = decode_codes(line, &corrupt);
            std::cout << out << "\n";
        } else {
            std::cout << "Unknown mode. Use E, D, or Q.\n";
            continue;
        }

        if (corrupt) {
            std::cout << "corrupt.\n";
        }
    }
    return 0;
}
#endif