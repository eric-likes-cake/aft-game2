#include <iostream>
#include <fstream>
#include <string>
#include <vector>
//#include <unistd.h>
#include <sys/types.h>
//#include <pwd.h>
#include <algorithm>
#include <cstdio>

#include "record.h"

static std::string GetFilePath();
static std::fstream InitializeFile(std::string filepath, std::ios_base::openmode mode);

Record::Record(std::string _name, unsigned int _score) : name(_name), score(_score) {
    
}

std::string Record::GetName() {
    return name;
}

unsigned int Record::GetScore() {
    return score;
}

bool Record::Save() {
    
    std::vector<Record> scores = GetTopScores();
    scores.push_back(*this);
    
    std::string filepath = GetFilePath();
    std::fstream file = InitializeFile(filepath, std::ios::trunc | std::ios::out);
    
    std::vector<Record>::iterator it;
    int count = 0;
    for (it = scores.begin(); it != scores.end(); it++, count++) {
        
        if (count >= 3) {
            break;
        }
        
        std::cout << it->GetName() << " " << it->GetScore() << std::endl;
        file << it->GetName() << " " << it->GetScore() << std::endl;
    }
    
    file.close();
    return true;
}

std::vector<Record> Record::GetTopScores() {
    
    std::string filepath = GetFilePath();
    std::fstream file = InitializeFile(filepath, std::ios::in);
    
    std::vector<Record> scores;
    std::string line;
    
    while (std::getline(file, line)) {
        
        size_t last_space_pos = line.rfind(' ');
        std::string name = line.substr(0, last_space_pos);
        std::string score_str = line.substr(last_space_pos + 1);
        unsigned int score;
        
        try {
            score = std::stoi(score_str);
        } catch (...) {
            continue;
        }
        
        scores.push_back(Record(name, score));
    }
    
    file.close();
    
    std::sort(scores.begin(), scores.end(), [](Record a, Record b) {
        return a.GetScore() > b.GetScore();
    });
    
    return scores;
}

void Record::DeleteScoresFile() {
    
    std::string filepath = GetFilePath();
    std::remove(filepath.c_str());
}

static std::fstream InitializeFile(std::string filepath, std::ios_base::openmode mode) {
    
    std::fstream file;
    file.open(filepath, mode);
    
    if(!file.is_open()) {
        // create the file
        file.clear();
        file.open(filepath, std::ios::out);
        file.close();
        file.open(filepath, mode);
    }
    
    if (!file) {
        std::cerr << "Unable to open file " << filepath << std::endl;
        file.exceptions(std::ifstream::failbit);
    }
    
    return file;
}

static std::string GetFilePath() {
    // todo make work on linux and windows
    //char *homedir;

    //if ((homedir = getenv("HOME")) == NULL) {
    //    homedir = getpwuid(getuid())->pw_dir;
    //}
    //
    //return std::string(homedir) + "/.game-scores";
	return "C:\\Users\\eric\\.game-scores";
}
