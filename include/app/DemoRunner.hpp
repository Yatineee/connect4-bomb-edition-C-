#pragma once
#include <string>
#include <vector>

class DemoRunner {
public:
    static int run(const std::string& scenarioName);

private:
    static int runScenario(const std::string& name,
                           int rows, int cols,
                           const std::vector<int>& moves,
                           const std::vector<bool>& bombSeq,
                           const std::vector<double>& probSeq);
};
