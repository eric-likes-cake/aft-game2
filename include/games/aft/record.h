#include <string>
#include <vector>

#ifndef RECORD_H_INCLUDED
#define RECORD_H_INCLUDED

namespace EGC2::Aft {

    class Record {
        std::string name;
        int score;
    public:
        Record(std::string name, int score);
        std::string GetName();
        int GetScore();
        bool Save();
        bool IsValid();
        static std::vector<Record> GetTopScores();
        static void DeleteScoresFile();
    };
}

#endif
