//Complexity: <O(n + alphabet), O(n + alphabet)>
template<typename T_arr>
vector<int> lzw_encode(const T_arr& data, const T_arr& alphabet) {
    using T = T_arr::value_type;
    if (data.empty()) return {};
    map<T_arr, int> mp;
    for (int i = 0; i < alphabet.size(); ++i) mp[{alphabet[i]}] = i;
    vector<int> encoded;
    T_arr word;
    for (const auto& item : data) {
        word.push_back(item);
        if (!mp.count(word)) {
            mp[word] = mp.size();
            word.pop_back();
            encoded.push_back(mp[word]);
            word = T_arr(1, item);
        }
    }
    encoded.push_back(mp.at(word));
    return encoded;
}

//Complexity: <O(n + alphabet), O(n + alphabet)>
template<typename T_arr>
T_arr lzw_decode(const vector<int>& encoded, const T_arr& alphabet) {
    using T = T_arr::value_type;
    if (encoded.empty()) return {};
    vector<T_arr> mp; mp.reserve(alphabet.size() + encoded.size());
    for (int i = 0; i < alphabet.size(); ++i) mp.push_back({alphabet[i]});
    T_arr decoded = mp[encoded[0]], s = decoded;
    for (int i = 1; i < encoded.size(); ++i) {
        if (encoded[i] < mp.size()) {
            decoded.insert(decoded.end(), mp[encoded[i]].begin(), mp[encoded[i]].end());
            mp.push_back(s); mp.back().push_back(mp[encoded[i]][0]);
            s = mp[encoded[i]];
        } else {
            s.push_back(s[0]);
            decoded.insert(decoded.end(), s.begin(), s.end());
            mp.push_back(s);
        }
    }
    return decoded;
}


int get_bit_width(size_t x) {
    return x <= 1 ? 1 : __lg(x) + (x & (x - 1) ? 1 : 0);
}
string lzw_encode(const string& data) {
    if (data.empty()) return "";
    if (data.find_first_not_of("01") != string::npos) throw invalid_argument("nonbinary LZW input");
    vector<array<int, 2>> dict(2);
    string encoded;
    auto emit = [&](int code) {
        for (int i = get_bit_width(dict.size()) - 1; i >= 0; --i) encoded += char('0' + ((code >> i) & 1));
    };
    int cur = data[0] - '0';
    for (size_t i = 1; i < data.size(); ++i) {
        int bit = data[i] - '0';
        if (dict[cur][bit]) cur = dict[cur][bit];
        else {
            emit(cur);
            dict[cur][bit] = dict.size();
            dict.push_back({});
            cur = bit;
        }
    }
    emit(cur);
    return encoded;
}
string lzw_decode(const string& encoded) {
    if (encoded.find_first_not_of("01") != string::npos) throw invalid_argument("nonbinary LZW input");
    vector<int> codes;
    for (size_t pos = 0; pos < encoded.size();) {
        int width = get_bit_width(codes.size() + 2), code = 0;
        if (encoded.size() - pos < width) throw invalid_argument("truncated LZW code");
        for (int i = 0; i < width; ++i) code = (code << 1) | (encoded[pos++] - '0');
        if (code > codes.size() + 1) throw invalid_argument("invalid LZW code");
        codes.push_back(code);
    }
    return lzw_decode(codes, string("01"));
}
