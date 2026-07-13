#include "Researcher.h"

Researcher::Researcher()
    : fullName(""),
      capacity(0),
      assignedArtifacts(nullptr),
      numAssigned(0)
{
}

Researcher::Researcher(const std::string &name, int cap)
    : fullName(name),
      capacity(cap),
      assignedArtifacts(nullptr),
      numAssigned(0)
{
    if (capacity > 0)
        assignedArtifacts = new int[capacity];
}

Researcher::Researcher(const Researcher& other)
    : fullName(other.fullName),
      capacity(other.capacity),
      assignedArtifacts(nullptr),
      numAssigned(other.numAssigned)
{
    if (capacity > 0) {
        assignedArtifacts = new int[capacity];
        for (int i = 0; i < numAssigned; ++i)
            assignedArtifacts[i] = other.assignedArtifacts[i];
    }
}

Researcher::~Researcher()
{
    delete[] assignedArtifacts;
    assignedArtifacts = nullptr;
}

bool Researcher::addArtifact(int artifactID)
{
    if (numAssigned >= capacity || hasArtifact(artifactID)) return false;
    assignedArtifacts[numAssigned++] = artifactID;
    return true;
}

bool Researcher::removeArtifact(int artifactID)
{
    for (int i = 0; i < numAssigned; i++) {
        if (assignedArtifacts[i] == artifactID) {
            for (int j = i; j < numAssigned - 1; j++)
                assignedArtifacts[j] = assignedArtifacts[j + 1];
            numAssigned--;
            return true;
        }
    }
    return false;
}

void Researcher::removeAllArtifacts()
{
    numAssigned = 0;
}

bool Researcher::hasArtifact(int artifactID) const
{
    for (int i = 0; i < numAssigned; i++)
        if (assignedArtifacts[i] == artifactID) return true;
    return false;
}
