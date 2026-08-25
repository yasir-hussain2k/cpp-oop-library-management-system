#ifndef MEMBER_HPP
#define MEMBER_HPP

#include <string>

class Member {
private:
  int id;
  std::string name;
  std::string role;

public:
  Member();
  Member(int id, const std::string &name);
  Member(int id, const std::string &name, const std::string &role);

  int getId() const;
  std::string getName() const;
  std::string getRole() const;
  void setRole(const std::string &newRole);
};

#endif
