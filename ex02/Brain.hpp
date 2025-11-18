#ifndef __BRAIN_HPP__
#define __BRAIN_HPP__

#include <iostream>
#include <string>

class Brain{
    public:
        Brain();
        Brain(const Brain &other);
        Brain &operator=(const Brain &other);
        ~Brain();

        void setIdea(int idx, const std::string &idea);
        std::string getIdea(int idx) const;
    private:
        std::string ideas[100];
};

#endif //__BRAIN_HPP__