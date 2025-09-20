#ifndef MYDATASTORE_H
#define MYDATASTORE_H

#include "datastore.h"
#include <vector>
#include <string>
#include <set>
#include <iostream>
#include <map>

/**
 * MyDataStore
 * Derived from DataStore to manage products, users, and carts.
 * Uses a carts_ map to associate usernames with their carts.
 */
class MyDataStore : public DataStore {
public:
  MyDataStore();
  virtual ~MyDataStore();

  // Adds a product to the store
  virtual void addProduct(Product* p);

  // Adds a user to the store
  virtual void addUser(User* u);

  // Performs a search for products using the given keywords.
  // type 0 = intersection, type 1 = union
  virtual std::vector<Product*> search(std::vector<std::string>& terms, int type);

  // Dumps the current database to the given ostream
  virtual void dump(std::ostream& ofile);

  // Cart operations
  void addToCart(const std::string& username, int hitIndex, const std::vector<Product*>& hits);
  void viewCart(const std::string& username);
  void buyCart(const std::string& username);

private:
  // Stores all products and users
  std::vector<Product*> products_;
  std::vector<User*> users_;

  // Maps keywords to sets of products for fast search
  std::map<std::string, std::set<Product*>> keywordToProducts_;

  // NEW: carts map for each user (username → their cart)
  std::map<std::string, std::vector<Product*>> carts_;

  // Helper function to update the keyword mapping for a product
  void updateKeywordMap(Product* p);

  // Helper to locate a user pointer by username
  User* findUser(const std::string& username) const;
};

#endif
