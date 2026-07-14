#pragma once

#include <string>

class StudySession {
private:
    std::string course_name;
    std::string topic;
    int minutes;
    bool completed;

    bool isValidMinutes(int value) const;

public:
    StudySession();
    StudySession(std::string course_name, std::string topic, int minutes);

    std::string getTopic() const;
    int getMinutes() const;
    bool isCompleted() const;

    void setMinutes(int value);
    void markCompleted();
    void renameTopic(std::string new_topic);
};
