#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <iomanip>
#include <ctime>

enum Color { RED, BLACK };

struct RBNode {
    std::string key;           // Stock symbol
    std::vector<std::pair<double, std::string>> history; // (price, timestamp) pairs
    double minPrice;           // Min price in subtree
    double maxPrice;           // Max price in subtree
    std::string minTimestamp;  // Timestamp of min price
    std::string maxTimestamp;  // Timestamp of max price
    RBNode* left;
    RBNode* right;
    RBNode* parent;
    Color color;

    RBNode(std::string k, double v, std::string ts)
        : key(k), minPrice(v), maxPrice(v), minTimestamp(ts), maxTimestamp(ts),
          left(nullptr), right(nullptr), parent(nullptr), color(RED) {
        history.emplace_back(v, ts);
    }
};

class RedBlackTree {
private:
    RBNode* root;

    void rotateLeft(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left != nullptr) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
        updateMinMax(x);
        updateMinMax(y);
    }

    void rotateRight(RBNode* x) {
        RBNode* y = x->left;
        x->left = y->right;
        if (y->right != nullptr) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
        updateMinMax(x);
        updateMinMax(y);
    }

    void fixInsert(RBNode* z) {
        while (z->parent != nullptr && z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                RBNode* y = z->parent->parent->right;
                if (y != nullptr && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            } else {
                RBNode* y = z->parent->parent->left;
                if (y != nullptr && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void updateMinMax(RBNode* node) {
        if (!node) return;
        double minP = node->history.back().first;
        double maxP = node->history.back().first;
        std::string minT = node->history.back().second;
        std::string maxT = node->history.back().second;

        for (const auto& [price, ts] : node->history) {
            if (price < minP) { minP = price; minT = ts; }
            if (price > maxP) { maxP = price; maxT = ts; }
        }
        node->minPrice = std::min(minP, std::min(node->left ? node->left->minPrice : std::numeric_limits<double>::max(),
                                                 node->right ? node->right->minPrice : std::numeric_limits<double>::max()));
        node->maxPrice = std::max(maxP, std::max(node->left ? node->left->maxPrice : -std::numeric_limits<double>::max(),
                                                 node->right ? node->right->maxPrice : -std::numeric_limits<double>::max()));
        node->minTimestamp = node->minPrice == minP ? minT :
                             (node->left && node->left->minPrice == node->minPrice ? node->left->minTimestamp :
                              node->right->minTimestamp);
        node->maxTimestamp = node->maxPrice == maxP ? maxT :
                             (node->left && node->left->maxPrice == node->maxPrice ? node->left->maxTimestamp :
                              node->right->maxTimestamp);
    }

    RBNode* insertHelper(RBNode* node, std::string key, double value, std::string timestamp, RBNode* parent) {
        if (node == nullptr) {
            return new RBNode(key, value, timestamp);
        }
        if (key < node->key) {
            node->left = insertHelper(node->left, key, value, timestamp, node);
            node->left->parent = node;
        } else if (key > node->key) {
            node->right = insertHelper(node->right, key, value, timestamp, node);
            node->right->parent = node;
        } else {
            node->history.emplace_back(value, timestamp);
        }
        updateMinMax(node);
        return node;
    }

    void inOrderHelper(RBNode* node, std::vector<std::tuple<std::string, double, std::string, double, std::string, double, std::string>>& data) {
        if (node != nullptr) {
            inOrderHelper(node->left, data);
            data.emplace_back(node->key, node->history.back().first, node->history.back().second,
                              node->minPrice, node->minTimestamp, node->maxPrice, node->maxTimestamp);
            inOrderHelper(node->right, data);
        }
    }

    void querySubtreeRange(RBNode* node, const std::string& startSymbol, const std::string& endSymbol,
                           const std::string& startDate, const std::string& endDate,
                           double& minPrice, double& maxPrice, std::string& minTs, std::string& maxTs) {
        if (node == nullptr) return;
        if (node->key < startSymbol) {
            querySubtreeRange(node->right, startSymbol, endSymbol, startDate, endDate, minPrice, maxPrice, minTs, maxTs);
            return;
        }
        if (node->key > endSymbol) {
            querySubtreeRange(node->left, startSymbol, endSymbol, startDate, endDate, minPrice, maxPrice, minTs, maxTs);
            return;
        }
        for (const auto& [price, ts] : node->history) {
            if (ts >= startDate && ts <= endDate) {
                if (price < minPrice) { minPrice = price; minTs = ts; }
                if (price > maxPrice) { maxPrice = price; maxTs = ts; }
            }
        }
        querySubtreeRange(node->left, startSymbol, endSymbol, startDate, endDate, minPrice, maxPrice, minTs, maxTs);
        querySubtreeRange(node->right, startSymbol, endSymbol, startDate, endDate, minPrice, maxPrice, minTs, maxTs);
    }

    void deleteTree(RBNode* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    RedBlackTree() : root(nullptr) {}

    ~RedBlackTree() {
        deleteTree(root);
    }

    void insertOrUpdate(std::string key, double value, std::string timestamp) {
        root = insertHelper(root, key, value, timestamp, nullptr);
        fixInsert(root);
    }

    std::vector<std::tuple<std::string, double, std::string, double, std::string, double, std::string>> getSortedData() {
        std::vector<std::tuple<std::string, double, std::string, double, std::string, double, std::string>> data;
        inOrderHelper(root, data);
        return data;
    }

    void getSubtreeMinMax(const std::string& startSymbol, const std::string& endSymbol,
                          const std::string& startDate, const std::string& endDate,
                          double& minPrice, double& maxPrice, std::string& minTs, std::string& maxTs) {
        minPrice = std::numeric_limits<double>::max();
        maxPrice = -std::numeric_limits<double>::max();
        querySubtreeRange(root, startSymbol, endSymbol, startDate, endDate, minPrice, maxPrice, minTs, maxTs);
    }

    double getGlobalMinPrice() { return root ? root->minPrice : std::numeric_limits<double>::max(); }
    double getGlobalMaxPrice() { return root ? root->maxPrice : -std::numeric_limits<double>::max(); }
    std::string getGlobalMinTimestamp() { return root ? root->minTimestamp : ""; }
    std::string getGlobalMaxTimestamp() { return root ? root->maxTimestamp : ""; }
};

void readCSVAndInsert(RedBlackTree& rbt, const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error opening CSV file: " << filename << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line); // Skip header
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string timestamp, symbol, priceStr;
        std::getline(ss, timestamp, ',');
        std::getline(ss, symbol, ',');
        std::getline(ss, priceStr, ',');
        double price = std::stod(priceStr);
        rbt.insertOrUpdate(symbol, price, timestamp);
    }
    file.close();
}

void outputToCSV(const std::vector<std::tuple<std::string, double, std::string, double, std::string, double, std::string>>& data,
                 const std::string& timestamp) {
    std::ofstream file("output_stocks.csv", std::ios::trunc);
    if (!file) {
        std::cerr << "Error opening output CSV file." << std::endl;
        return;
    }
    file << "Timestamp,Symbol,Price,MinPrice,MinTimestamp,MaxPrice,MaxTimestamp\n";
    for (const auto& [symbol, price, ts, minPrice, minTs, maxPrice, maxTs] : data) {
        file << timestamp << "," << symbol << "," << price << ","
             << minPrice << "," << minTs << "," << maxPrice << "," << maxTs << "\n";
    }
    file.close();
    
}

int main() {
    RedBlackTree rbt;
    readCSVAndInsert(rbt, "stocks.csv");

    auto sortedData = rbt.getSortedData();
    outputToCSV(sortedData, "2025-09-26 14:18:00");

    // Global min/max insights
    std::cout << "Global Min Price: $" << rbt.getGlobalMinPrice() << " at " << rbt.getGlobalMinTimestamp() << std::endl;
    std::cout << "Global Max Price: $" << rbt.getGlobalMaxPrice() << " at " << rbt.getGlobalMaxTimestamp() << std::endl;

    // Subtree min/max for AAPL to MSFT, 14:08:00 to 14:12:00
    double minPrice, maxPrice;
    std::string minTs, maxTs;
    rbt.getSubtreeMinMax("AAPL", "MSFT", "2025-09-26 14:08:00", "2025-09-26 14:12:00", minPrice, maxPrice, minTs, maxTs);
    std::cout << "Subtree Min Price (AAPL-MSFT, 14:08-14:12): $" << minPrice << " at " << minTs << std::endl;
    std::cout << "Subtree Max Price (AAPL-MSFT, 14:08-14:12): $" << maxPrice << " at " << maxTs << std::endl;

    return 0;
}