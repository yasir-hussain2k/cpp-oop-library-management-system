#ifndef MEMBER_HPP
#define MEMBER_HPP

#include <string>

class Member {
private:
  int id;
  std::string name;

public:
  Member(int id, const std::string &name);

  int getId() const;
  std::string getName() const;
};

#endif
