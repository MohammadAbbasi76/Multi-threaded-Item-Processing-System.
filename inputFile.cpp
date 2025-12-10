#include "inputFile.h"


ItemPartTwo::ItemPartTwo(int id, const std::string &name) : id(id), name(name) {}

int ItemPartTwo::getId() const { 
  return id; 
}

std::string ItemPartTwo::getName() const { 
  return name; 
}

json ItemPartTwo::toJson() const {
  return {{"_id", id}, {"_name", name}};
}

ItemPartTwo ItemPartTwo::fromJson(const json& j) {
  return ItemPartTwo(j["_id"].get<int>(), j["_name"].get<std::string>());
}

void ItemPartTwo::display() const {
  std::cout << "ID: " << id << ", Name: " << name << std::endl;
}

JsonFileReaderPartTwo::JsonFileReaderPartTwo(const std::string& filePath) : filePath(filePath) {}

json JsonFileReaderPartTwo::read() const {
  std::ifstream inputFile(filePath);
  if (!inputFile.is_open()) {
    throw std::runtime_error("Failed to open file: " + filePath);
  }

  json parsedJson;
  inputFile >> parsedJson;
  inputFile.close();
  return parsedJson;
}

void ItemRepositoryPartTwo::addItems(const std::vector<ItemPartTwo>& newItemsList) {
  std::lock_guard<std::mutex> lockGuard(repositoryMutex);
  itemCollection.insert(itemCollection.end(), newItemsList.begin(), newItemsList.end());
}

size_t ItemRepositoryPartTwo::size() const {
  return itemCollection.size();
}

const std::vector<ItemPartTwo>& ItemRepositoryPartTwo::getItems() const {
  return itemCollection;
}

void ItemRepositoryPartTwo::displayAll() const {
  for (const auto& singleItem : itemCollection) {
    singleItem.display();
  }
}

ItemProcessorPartTwo::ItemProcessorPartTwo(json& jsonArrayRef, ItemRepositoryPartTwo& repoRef, int startIdx, int endIdx)
  : jsonArrayRef(jsonArrayRef), repoRef(repoRef), startIdx(startIdx), endIdx(endIdx) {}

void ItemProcessorPartTwo::process() {
  std::vector<ItemPartTwo> localItemsList;
  localItemsList.reserve(endIdx - startIdx);

  for (int idx = startIdx; idx < endIdx; ++idx) {
    ItemPartTwo itemObj = ItemPartTwo::fromJson(jsonArrayRef[idx]);
    localItemsList.push_back(itemObj);
  }

  repoRef.addItems(localItemsList);
}

ThreadManagerPartTwo::ThreadManagerPartTwo(const json& jsonArray, ItemRepositoryPartTwo& repoRef, int batchSize)
  : jsonArray(jsonArray), repoRef(repoRef), batchSize(batchSize) {}

void ThreadManagerPartTwo::processInParallel() {
  int totalItems = jsonArray.size();
  int threadCount = totalItems / batchSize + (totalItems % batchSize ? 1 : 0);
  
  std::vector<std::thread> threadPool;
  threadPool.reserve(threadCount);

  for (int idx = 0; idx < threadCount; ++idx) {
    int startPosition = idx * batchSize;
    int endPosition = std::min(startPosition + batchSize, totalItems);

    ItemProcessorPartTwo processorInstance(jsonArray, repoRef, startPosition, endPosition);
    threadPool.emplace_back(&ItemProcessorPartTwo::process, processorInstance);
  }

  for (auto& threadHandle : threadPool) {
    threadHandle.join();
  }
}

int ThreadManagerPartTwo::getItemCount() const {
  return jsonArray.size();
}

FileProcessorApplicationPartTwo::FileProcessorApplicationPartTwo(int batchSize) 
  : batchSize(batchSize) {}

void FileProcessorApplicationPartTwo::run(const std::string& userFilePath) {
  try {
    JsonFileReaderPartTwo fileReader(userFilePath);
    json parsedData = fileReader.read();

    std::cout << "Successfully read " << parsedData.size() << " items from file." << std::endl;

    ThreadManagerPartTwo threadMgr(parsedData, itemRepo, batchSize);
    
    std::cout << "Processing items with multiple threads..." << std::endl;
    threadMgr.processInParallel();

    std::cout << "Processing complete. Total items in repository: " 
              << itemRepo.size() << std::endl;
    itemRepo.displayAll();

  } catch (const std::exception& ex) {
    std::cerr << "Error: " << ex.what() << std::endl;
  }
}

const ItemRepositoryPartTwo& FileProcessorApplicationPartTwo::getRepository() const {
  return itemRepo;
}
