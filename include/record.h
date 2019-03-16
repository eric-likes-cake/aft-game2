#include <string>
#include <vector>
#include <fstream>

#ifndef RECORD_H_INCLUDED
#define RECORD_H_INCLUDED

class Record {
    
    std::string name;
    unsigned int score;
    
public:
    Record(std::string name, unsigned int score);
    std::string GetName();
    unsigned int GetScore();
    bool Save();
    static std::vector<Record> GetTopScores();
    static void DeleteScoresFile();
};

#endif
