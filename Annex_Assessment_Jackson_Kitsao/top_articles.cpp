/******************************************************************************

 Tested on the online C++ Compiler (https://www.onlinegdb.com/)

*******************************************************************************/

#include <bits/stdc++.h>
using namespace std;

struct Article {
    string name;
    int comments;
};

// Fetch using system curl
string fetch(string url) {
    string cmd = "curl -s \"" + url + "\"";
    string result;

    char buffer[256];
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) return "";

    while (fgets(buffer, sizeof(buffer), pipe)) {
        result += buffer;
    }

    pclose(pipe);
    return result;
}

// Extract value between quotes (no external libraries available)
string extractString(const string& s, const string& key, size_t& pos) {
    size_t start = s.find(key, pos);
    if (start == string::npos) return "";

    start = s.find(":", start);
    if (start == string::npos) return "";

    start++;

    // skip spaces/null
    while (start < s.size() && (s[start] == ' ')) start++;

    if (s.substr(start, 4) == "null") return "";

    size_t firstQuote = s.find("\"", start);
    size_t secondQuote = s.find("\"", firstQuote + 1);

    if (firstQuote == string::npos || secondQuote == string::npos) return "";

    pos = secondQuote;
    return s.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

int extractInt(const string& s, const string& key, size_t& pos) {
    size_t start = s.find(key, pos);
    if (start == string::npos) return 0;

    start = s.find(":", start);
    if (start == string::npos) return 0;

    start++;

    while (start < s.size() && (s[start] == ' ')) start++;

    if (s.substr(start, 4) == "null") return 0;

    size_t end = start;
    while (end < s.size() && isdigit(s[end])) end++;

    pos = end;
    return stoi(s.substr(start, end - start));
}

vector<string> topArticles(int limit) {
    vector<Article> articles;

    int page = 1;
    int total_pages = 1;

    while (page <= total_pages) {
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);

        cout << "Fetching page " << page << endl;

        string res = fetch(url);

        // Extract total_pages
        size_t tp_pos = 0;
        total_pages = extractInt(res, "\"total_pages\"", tp_pos);
        if (total_pages == 0) total_pages = 1;

        size_t pos = 0;

        while (true) {
            string title = extractString(res, "\"title\"", pos);
            string story = extractString(res, "\"story_title\"", pos);
            int comments = extractInt(res, "\"num_comments\"", pos);

            if (title == "" && story == "" && comments == 0) break;

            string name = (title != "") ? title : story;
            if (name == "") continue;

            articles.push_back({name, comments});
        }

        page++;
    }

    // Sort
    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments)
            return a.comments > b.comments;
        return a.name > b.name;
    });

    vector<string> result;

    for (int i = 0; i < min(limit, (int)articles.size()); i++) {
        result.push_back(articles[i].name);
    }

    return result;
}

int main() {
    int limit = 2;

    vector<string> res = topArticles(limit);

    cout << "\nTop Articles:\n";
    for (auto& s : res) {
        cout << s << endl;
    }

    return 0;
}