#include <string>
#include <vector>
#include <fstream>

#ifndef RECORD_H_INCLUDED
#define RECORD_H_INCLUDED

class Record {
    
    std::string name;
    uint score;
    
public:
    Record(std::string name, uint score);
    std::string GetName();
    uint GetScore();
    bool Save();
    static std::vector<Record> GetTopScores();
    static void DeleteScoresFile();
};

bool RecordNameCompare(Record a, Record b);

#endif
