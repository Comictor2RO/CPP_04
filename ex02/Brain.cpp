#include "Brain.hpp"

Brain::Brain()
{
	for (int i = 0; i < 100; ++i)
		ideas[i] = "";
}

Brain::Brain(const Brain &other)
{
	for (int i = 0; i < 100; ++i)
		ideas[i] = other.ideas[i];
}

Brain &Brain::operator=(const Brain &other)
{
	if (this == &other)
		return *this;
	for (int i = 0; i < 100; ++i)
		ideas[i] = other.ideas[i];
	return *this;
}

Brain::~Brain() {}

void Brain::setIdea(int idx, const std::string &idea)
{
	if (idx < 0 || idx >= 100)
		return;
	ideas[idx] = idea;
}

std::string Brain::getIdea(int idx) const
{
	if (idx < 0 || idx >= 100)
		return std::string();
	return ideas[idx];
}
