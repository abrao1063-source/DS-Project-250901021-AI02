#include "star_loader.h"
#include <algorithm>
#include <fstream>
#include <iostream>

// Helper: cuts one CSV line into pieces at the commas.
// Commas inside "quotes" are kept as part of the text.
static vector<string> splitCsv(const string& line) {
    vector<string> out;
    string cur;
    bool inQuotes = false;
    for (char c : line) {
        if (c == '"') inQuotes = !inQuotes;
        else if (c == ',' && !inQuotes) { out.push_back(cur); cur.clear(); }
        else if (c != '\r') cur += c;
    }
    out.push_back(cur);
    return out;
}

vector<Star> loadStars(const string& path, size_t limit) {
    vector<Star> stars;

    // 1. Open the file
    ifstream in(path);
    if (!in) { cerr << "Cannot open " << path << "\n"; return stars; }

    // 2. Read the header line and find the columns we need by name
    string line;
    getline(in, line);
    vector<string> header = splitCsv(line);

    int iId = -1, iName = -1, iX = -1, iY = -1, iZ = -1, iMag = -1;
    for (int i = 0; i < (int)header.size(); i++) {
        if (header[i] == "id") iId = i;
        else if (header[i] == "proper") iName = i;
        else if (header[i] == "x") iX = i;
        else if (header[i] == "y") iY = i;
        else if (header[i] == "z") iZ = i;
        else if (header[i] == "mag") iMag = i;
    }
    if (iId < 0 || iX < 0 || iY < 0 || iZ < 0 || iMag < 0) {
        cerr << "Missing required columns\n";
        return stars;
    }

    // 3. Read every data line and build a Star from it
    int need = max(max(iId, iMag), max(iX, max(iY, iZ)));
    while (getline(in, line)) {
        vector<string> f = splitCsv(line);
        if ((int)f.size() <= need) continue;   // broken line, skip it
        try {
            Star s;
            s.id = stoi(f[iId]);
            s.name = (iName >= 0 && iName < (int)f.size()) ? f[iName] : "";
            s.x = stod(f[iX]);
            s.y = stod(f[iY]);
            s.z = stod(f[iZ]);
            s.mag = stod(f[iMag]);
            stars.push_back(s);
        } catch (...) { continue; }            // bad number, skip this row
        if (limit && stars.size() >= limit) break;
    }

    // 4. Give the list back
    return stars;
}