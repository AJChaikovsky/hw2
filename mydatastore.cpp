#include "mydatastore.h"
#include "util.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <string>

MyDataStore::MyDataStore() { }

MyDataStore::~MyDataStore() {
  // clean up dynamically allocated products and users
  for(Product* p : products_) {
    delete p;
  }
  for(User* u : users_) {
    delete u;
  }
}

// Helper to locate a user by name
User* MyDataStore::findUser(const std::string& username) const {
  for(User* u : users_) {
    if(u && convToLower(u->getName()) == convToLower(username)) {
      return u;
    }
  }
  return nullptr;
}

// Adds a product and updates keyword map
void MyDataStore::addProduct(Product* p) {
  if(!p) return;
  products_.push_back(p);
  updateKeywordMap(p);
}

// Adds a user and initializes their cart
void MyDataStore::addUser(User* u) {
  if(!u) return;
  users_.push_back(u);
  carts_.emplace(u->getName(), std::vector<Product*>{});
}

// Updates keyword map with all keywords from a product
void MyDataStore::updateKeywordMap(Product* p) {
  std::set<std::string> keys = p->keywords();
  for(const std::string& k : keys) {
    keywordToProducts_[k].insert(p);
  }
}

// Performs a search (AND for type=0, OR for type=1)
std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type) {
  std::set<Product*> result;

  if(terms.empty()) return std::vector<Product*>();

  for(size_t i = 0; i < terms.size(); ++i) {
    std::string key = convToLower(terms[i]);
    auto it = keywordToProducts_.find(key);
    std::set<Product*> hits;
    if(it != keywordToProducts_.end()) {
      hits = it->second;
    }

    if(i == 0) {
      result = hits;
    } else {
      if(type == 0) {
        // AND: intersection
        std::set<Product*> temp;
        std::set_intersection(result.begin(), result.end(),
                              hits.begin(), hits.end(),
                              std::inserter(temp, temp.begin()));
        result = temp;
      } else {
        // OR: union
        result.insert(hits.begin(), hits.end());
      }
    }
  }

  return std::vector<Product*>(result.begin(), result.end());
}

// Dumps products and users to output stream
void MyDataStore::dump(std::ostream& ofile) {
  ofile << "<products>\n";
  for(Product* p : products_) {
    p->dump(ofile);
  }
  ofile << "</products>\n";
  ofile << "<users>\n";
  for(User* u : users_) {
    u->dump(ofile);
  }
  ofile << "</users>\n";
}

// Adds a product to a user's cart
void MyDataStore::addToCart(const std::string& username, int hitIndex,
                            const std::vector<Product*>& hits) {
  User* u = findUser(username);
  if(!u || hitIndex < 1 || hitIndex > static_cast<int>(hits.size())) {
    std::cout << "Invalid request" << std::endl;
    return;
  }
  carts_[u->getName()].push_back(hits[hitIndex - 1]);
}

// Displays the contents of a user's cart
void MyDataStore::viewCart(const std::string& username) {
  User* u = findUser(username);
  if(!u) {
    std::cout << "Invalid username" << std::endl;
    return;
  }
  std::vector<Product*>& cart = carts_[u->getName()];
  for(size_t i = 0; i < cart.size(); ++i) {
    std::cout << "Item " << i + 1 << std::endl;
    std::cout << cart[i]->displayString() << std::endl << std::endl;
  }
}

// Attempts to buy all products in a user's cart
void MyDataStore::buyCart(const std::string& username) {
  User* u = findUser(username);
  if(!u) {
    std::cout << "Invalid username" << std::endl;
    return;
  }

  std::vector<Product*>& cart = carts_[u->getName()];
  std::vector<Product*> leftovers;

  for(Product* p : cart) {
    if(!p) continue;
    double price = p->getPrice();
    if(p->getQty() > 0 && u->getBalance() >= price) {
      u->deductAmount(price);
      p->subtractQty(1);
    } else {
      leftovers.push_back(p);
    }
  }
  cart.swap(leftovers);
}
