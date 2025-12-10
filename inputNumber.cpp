#include "inputNumber.h"

ItemPartOne::ItemPartOne(int id, const std::string &name) : id(id), name(name) {}

int ItemPartOne::getId() const { 
  return id; 
}

std::string ItemPartOne::getName() const { 
  return name; 
}

json ItemPartOne::toJson() const {
  return {{"_id", id}, {"_name", name}};
}

ItemPartOne ItemPartOne::fromJson(const json& j) {
  return ItemPartOne(j["_id"].get<int>(), j["_name"].get<std::string>());
}

std::vector<ItemPartOne> ItemGenerator::generateItems(char threadName, int count) {
  std::vector<ItemPartOne> itemsList;
  itemsList.reserve(count);
  
  for (int i = 0; i < count; ++i) {
    int itemId = i + 1;
    std::string itemName = std::string(1, threadName) + "-" + std::to_string(itemId);
    itemsList.emplace_back(itemId, itemName);
  }
  
  return itemsList;
}

JsonWriterPartOne::JsonWriterPartOne(json& jsonDataRef, std::mutex& mutexRef) 
  : jsonDataRef(jsonDataRef), mutexRef(mutexRef) {}

void JsonWriterPartOne::writeItems(const std::vector<ItemPartOne>& itemsToWrite) {
  std::lock_guard<std::mutex> lockGuard(mutexRef);
  for (const auto &singleItem : itemsToWrite) {
    jsonDataRef.push_back(singleItem.toJson());
  }
}

void JsonWriterPartOne::saveToFile(const json& jsonContent, const std::string& filename) {
  std::ofstream fileStream(filename);
  fileStream << jsonContent.dump(4);
  fileStream.close();
}

ThreadWorkerPartOne::ThreadWorkerPartOne(json& jsonDataRef, std::mutex& mutexRef, int itemCountPerThread)
  : jsonDataRef(jsonDataRef), mutexRef(mutexRef), itemCountPerThread(itemCountPerThread) {}

void ThreadWorkerPartOne::execute(int threadId) {
  char threadCharacter = 'a' + (threadId % 26);
  std::vector<ItemPartOne> generatedItems = ItemGenerator::generateItems(threadCharacter, itemCountPerThread);
  JsonWriterPartOne writerInstance(jsonDataRef, mutexRef);
  writerInstance.writeItems(generatedItems);
}

ItemProcessorPartOne::ItemProcessorPartOne(int itemCountPerThread, const std::string& outputFile)
  : itemCountPerThread(itemCountPerThread), outputFile(outputFile) {
  jsonOutput = json::array();
}

void ItemProcessorPartOne::process(int totalItemCount) {
  int threadCount = totalItemCount / itemCountPerThread;
  std::vector<std::thread> threadPool;
  ThreadWorkerPartOne workerInstance(jsonOutput, mutexLock, itemCountPerThread);

  for (int i = 0; i < threadCount; ++i) {
    threadPool.emplace_back(&ThreadWorkerPartOne::execute, &workerInstance, i);
  }

  for (auto &threadRef : threadPool) {
    threadRef.join();
  }

  JsonWriterPartOne::saveToFile(jsonOutput, outputFile);
}

InputValidatorPartOne::InputValidatorPartOne(int minRange, int maxRange) 
  : minRange(minRange), maxRange(maxRange) {}

bool InputValidatorPartOne::isValid(int inputValue) const {
  return inputValue >= minRange && inputValue <= maxRange;
}

int InputValidatorPartOne::getMinValue() const { 
  return minRange; 
}

int InputValidatorPartOne::getMaxValue() const { 
  return maxRange; 
}

ApplicationPartOne::ApplicationPartOne(int minRange, int maxRange, int itemCountPerThread)
  : validatorInstance(minRange, maxRange), itemCountPerThread(itemCountPerThread) {}

void ApplicationPartOne::run( int userInput) {

  if (validatorInstance.isValid(userInput)) {
    ItemProcessorPartOne processorInstance(itemCountPerThread);
    processorInstance.process(userInput);
  } else {
    std::cerr << "Input number is out of range." << std::endl;
  }
}

