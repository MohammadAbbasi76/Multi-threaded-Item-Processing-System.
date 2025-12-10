#include <fstream>
#include <iostream>
#include <mutex>
#include <nlohmann/json.hpp>
#include <thread>
#include <vector>

using json = nlohmann::json;

class ItemPartOne {
private:
  int id;
  std::string name;

public:
  ItemPartOne(int id, const std::string &name);
  int getId() const;
  std::string getName() const;
  json toJson() const;
  static ItemPartOne fromJson(const json& j);
};

class ItemGenerator {
public:
  static std::vector<ItemPartOne> generateItems(char threadName, int count);
};

class JsonWriterPartOne {
private:
  json& jsonDataRef;
  std::mutex& mutexRef;

public:
  JsonWriterPartOne(json& jsonDataRef, std::mutex& mutexRef);
  void writeItems(const std::vector<ItemPartOne>& itemsToWrite);
  static void saveToFile(const json& jsonContent, const std::string& filename);
};

class ThreadWorkerPartOne {
private:
  json& jsonDataRef;
  std::mutex& mutexRef;
  int itemCountPerThread;

public:
  ThreadWorkerPartOne(json& jsonDataRef, std::mutex& mutexRef, int itemCountPerThread);
  void execute(int threadId);
};

class ItemProcessorPartOne {
private:
  json jsonOutput;
  std::mutex mutexLock;
  int itemCountPerThread;
  std::string outputFile;

public:
  ItemProcessorPartOne(int itemCountPerThread, const std::string& outputFile = "item.json");
  void process(int totalItemCount);
};

class InputValidatorPartOne {
private:
  int minRange;
  int maxRange;

public:
  InputValidatorPartOne(int minRange, int maxRange);
  bool isValid(int inputValue) const;
  int getMinValue() const;
  int getMaxValue() const;
};

class ApplicationPartOne {
private:
  InputValidatorPartOne validatorInstance;
  int itemCountPerThread;

public:
  ApplicationPartOne(int minRange, int maxRange, int itemCountPerThread);
  void run( int userInput);
};
