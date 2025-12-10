#include <fstream>
#include <iostream>
#include <mutex>
#include <nlohmann/json.hpp>
#include <thread>
#include <vector>
#include <string>
using json = nlohmann::json;

class ItemPartTwo {
private:
  int id;
  std::string name;

public:
  ItemPartTwo(int id, const std::string &name);
  int getId() const;
  std::string getName() const;
  json toJson() const;
  static ItemPartTwo fromJson(const json& j);
  void display() const;
};

class JsonFileReaderPartTwo {
private:
  std::string filePath;

public:
  JsonFileReaderPartTwo(const std::string& filePath);
  json read() const;
};

class ItemRepositoryPartTwo {
private:
  std::vector<ItemPartTwo> itemCollection;
  std::mutex repositoryMutex;

public:
  void addItems(const std::vector<ItemPartTwo>& newItemsList);
  size_t size() const;
  const std::vector<ItemPartTwo>& getItems() const;
  void displayAll() const;
};

class ItemProcessorPartTwo {
private:
  json& jsonArrayRef;
  ItemRepositoryPartTwo& repoRef;
  int startIdx;
  int endIdx;

public:
  ItemProcessorPartTwo(json& jsonArrayRef, ItemRepositoryPartTwo& repoRef, int startIdx, int endIdx);
  void process();
};

class ThreadManagerPartTwo {
private:
  json jsonArray;
  ItemRepositoryPartTwo& repoRef;
  int batchSize;

public:
  ThreadManagerPartTwo(const json& jsonArray, ItemRepositoryPartTwo& repoRef, int batchSize = 1000);
  void processInParallel();
  int getItemCount() const;
};

class FileProcessorApplicationPartTwo {
private:
  ItemRepositoryPartTwo itemRepo;
  int batchSize;

public:
  FileProcessorApplicationPartTwo(int batchSize = 1000);
  void run(const std::string& userFilePath);
  const ItemRepositoryPartTwo& getRepository() const;
};
  