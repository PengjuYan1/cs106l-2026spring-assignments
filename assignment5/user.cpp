#include "user.h"

/**
 * Creates a new User with the given name and no friends.
 */
User::User(const std::string& name)
  : _name(name)
  , _friends(nullptr)
  , _size(0)
  , _capacity(0)
{
}

/**
 * Adds a friend to this User's list of friends.
 * @param name The name of the friend to add.
 */
void
User::add_friend(const std::string& name)
{
  if (_size == _capacity) {
    _capacity = 2 * _capacity + 1;
    std::string* newFriends = new std::string[_capacity];
    for (size_t i = 0; i < _size; ++i) {
      newFriends[i] = _friends[i];
    }
    delete[] _friends;
    _friends = newFriends;
  }

  _friends[_size++] = name;
}

/**
 * Returns the name of this User.
 */
std::string
User::get_name() const
{
  return _name;
}

/**
 * Returns the number of friends this User has.
 */
size_t
User::size() const
{
  return _size;
}

/**
 * Sets the friend at the given index to the given name.
 * @param index The index of the friend to set.
 * @param name The name to set the friend to.
 */
void User::set_friend(size_t index, const std::string& name)
{
  _friends[index] = name;
}

std::ostream& operator<<(std::ostream& out, const User& other)
{
  out << "User(name=" << other._name << ", friends=[";
  for (size_t i = 0; i < other._size; ++i) {
    out << other._friends[i];

    if (i + 1 < other._size) {
      out << ", ";
    }
  }

  out << "])";

  return out;
}

User::~User()
{
  delete[] _friends;
}

User::User(const User& other)
  : _name{other._name},
    _friends{other._capacity == 0 ? nullptr : new std::string[other._capacity]},
    _size{other._size},
    _capacity{other._capacity}
{
  for (size_t i = 0; i < _size; ++i) {
    _friends[i] = other._friends[i];
  }
}

User& User::operator+=(User& rhs)
{
  add_friend(rhs._name);
  rhs.add_friend(_name);

  return *this;
}

bool User::operator<(const User& rhs) const
{
  return _name < rhs._name;
}

User& User::operator=(const User& other)
{
  if (this == &other) {
    return *this;
  }

  std::string* newFriends =
    other._capacity == 0 ? nullptr : new std::string[other._capacity];

  for (size_t i = 0; i < other._size; ++i) {
    newFriends[i] = other._friends[i];
  }

  delete[] _friends;

  _name = other._name;
  _friends = newFriends;
  _size = other._size;
  _capacity = other._capacity;

  return *this;
}
