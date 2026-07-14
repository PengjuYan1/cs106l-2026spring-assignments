#include "class.h"

bool StudySession::isValidMinutes(int value) const {
    return value >= 0 && value <= 600;
}


StudySession::StudySession()
    : course_name{"cs106l"},
      topic{"Unknown"},
      minutes{0},
      completed{false}
    {}

StudySession::StudySession(std::string course_name, std::string topic, int minutes)
    : course_name{course_name},
      topic{topic},
      minutes{0},
      completed{false}
    {
        setMinutes(minutes);
    }

std::string StudySession::getTopic() const {
    return topic;
}

int StudySession::getMinutes() const {
    return minutes;
}

bool StudySession::isCompleted() const {
    return completed;
}

void StudySession::setMinutes(int value) {
    if(isValidMinutes(value)) minutes = value;
    else minutes = 0;
}

void StudySession::markCompleted() {
    completed = true;
}

void StudySession::renameTopic(std::string new_topic) {
    topic = new_topic;
}
