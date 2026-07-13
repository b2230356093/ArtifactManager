
#include "ArtifactManager.h"
#include <iostream>
#include <sstream>

ArtifactManager::ArtifactManager()
{
}

ArtifactManager::~ArtifactManager()
{
}

int ArtifactManager::tokenize(const std::string &line, std::string tokens[], int maxTokens) const
{
    std::istringstream iss(line);
    std::string tok;
    int count = 0;
    while (iss >> tok && count < maxTokens)
    {
        tokens[count++] = tok;
    }
    return count;
}

void ArtifactManager::parseAndExecute(const std::string &line) {
    if (line.empty()) return;
    std::string tokens[10];
    int count = tokenize(line, tokens, 10);
    if(count ==0) return;

    std::string command = tokens[0];
    if (command == "ADD_ARTIFACT") handleAddArtifact(tokens, count);
    else if (command == "REMOVE_ARTIFACT") handleRemoveArtifact(tokens, count);
    else if (command =="HIRE_RESEARCHER") handleHireResearcher(tokens,count);
    else if (command == "FIRE_RESEARCHER") handleFireResearcher(tokens,count);
    else if (command =="REQUEST") handleRequest(tokens, count);
    else if (command == "RETURN") handleReturn(tokens,count);
    else if (command == "RETURN_ALL") handleReturnAll(tokens, count);
    else if (command =="RESEARCHER_LOAD") handleResearcherLoad(tokens, count);
    else if (command =="MATCH_RARITY") handleMatchRarity(tokens,count);
    else if (command == "PRINT_UNASSIGNED") handlePrintUnassigned(tokens, count);
    else if (command == "PRINT_STATS") handlePrintStats(tokens, count);
    else if (command == "CLEAR") handleClear(tokens,count);
    else std::cout << "Error: Unknown command '" <<command << "'" << std::endl;
}

// =================== COMMAND HANDLERS ===================

void ArtifactManager::handleAddArtifact(const std::string tokens[], int count)
{
    int id = std::stoi(tokens[1]);
    std::string name = tokens[2];
    int rarity = std::stoi(tokens[3]);
    int value = std::stoi(tokens[4]);

    Artifact new_art(id,name,rarity,value);
    if (artifactTree.insertArtifact(new_art)) std::cout << "Artifact " << id << " added." << std::endl;
     else {
        std::cout << "Error: Artifact "<<id << " already exists." << std::endl;
    }}

void ArtifactManager::handleRemoveArtifact(const std::string tokens[], int count)
{
    if (count< 2) return;
    int id = std::stoi(tokens[1]);

    ArtifactNode* art_node = artifactTree.findArtifact(id);
    if (!art_node){
        std::cout<<"Error: Artifact " << id<< " not found." << std::endl;
        return;}

if (art_node->data.assignedToName!= "") {
        ResearcherNode* researcher_node = researcherTree.findResearcher(art_node->data.assignedToName);
        if (researcher_node) researcher_node->data.removeArtifact(id);
        }
    artifactTree.removeArtifact(id);
    std::cout<<"Artifact " <<id << " removed." << std::endl;
}

void ArtifactManager::handleHireResearcher(const std::string tokens[], int count)
{
    std::string name = tokens[1];
    int cap =std::stoi(tokens[2]);

    Researcher res(name, cap);
    if (researcherTree.insertResearcher(res)) std::cout <<"Researcher " << name << " hired." <<std::endl;
     else {
        std::cout << "Error: Researcher "<< name<<" already exists." <<std::endl;}}

void ArtifactManager::handleFireResearcher(const std::string tokens[], int count){
    std::string name = tokens[1];
    ResearcherNode* researcher_node = researcherTree.findResearcher(name);

    if (researcher_node) {
        for (int i=0; i<researcher_node->data.numAssigned ; i++) {
            artifactTree.clearAssignedTo(researcher_node->data.assignedArtifacts[i]);}

        researcherTree.removeResearcher(name);
        std::cout <<"Researcher "<< name<< " fired."<< std::endl;
    } else{
        std::cout << "Error: Researcher " << name << " not found." << std::endl;}}

void ArtifactManager::handleRequest(const std::string tokens[], int count){
    std::string researcher_name = tokens[1];
    int artifact_ıd = std::stoi(tokens[2]);

    ResearcherNode* researcher_node = researcherTree.findResearcher(researcher_name);
    ArtifactNode* artifact_node =artifactTree.findArtifact(artifact_ıd);

    if(!researcher_node){ std::cout <<"Error: Researcher " << researcher_name << " not found." << std::endl; return; }
    if(!artifact_node){ std::cout <<"Error: Artifact " << artifact_ıd<< " not found." << std::endl; return; }

    if(artifact_node->data.assignedToName!= "") {
        std::cout << "Error: Artifact "<<artifact_ıd<< " is already assigned." <<std::endl;}
    else if(researcher_node->data.numAssigned >=researcher_node->data.capacity){
        std::cout << "Error: Researcher " << researcher_name<< " is at full capacity."<< std::endl;}
    else{
        researcher_node->data.addArtifact(artifact_ıd);
        artifactTree.setAssignedTo(artifact_ıd, researcher_name);
        std::cout << "Artifact " << artifact_ıd << " assigned to " << researcher_name << "." << std::endl;}}

void ArtifactManager::handleReturn(const std::string tokens[], int count){
    std::string researcher_name = tokens[1];
    int artifact_ıd = std::stoi(tokens[2]);

    ResearcherNode* researcher_node =researcherTree.findResearcher(researcher_name);
    ArtifactNode* artifact_node =artifactTree.findArtifact(artifact_ıd);

    if(!researcher_node){ std::cout<<"Error: Researcher "<<researcher_name << " not found." <<std::endl; return; }
    if(!artifact_node){ std::cout<<"Error: Artifact " <<artifact_ıd << " not found." <<std::endl; return; }

    if(artifact_node->data.assignedToName == researcher_name){
        researcher_node->data.removeArtifact(artifact_ıd);
        artifactTree.clearAssignedTo(artifact_ıd);
        std::cout <<"Artifact "<< artifact_ıd<<" returned by " <<researcher_name << "." << std::endl;}
    else{
     std::cout << "Error: Invalid return request." << std::endl;}}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    if (count< 2) return;
    std::string researcher_name = tokens[1];

    ResearcherNode* researcher_node =researcherTree.findResearcher(researcher_name);
    if(!researcher_node){
        std::cout <<"Error: Researcher " <<researcher_name << " not found." <<std::endl;
        return;}

     for (int i=0 ; i<researcher_node->data.numAssigned ;i++) {
        artifactTree.clearAssignedTo(researcher_node->data.assignedArtifacts[i]);}

    researcher_node->data.removeAllArtifacts();
    std::cout<< "All artifacts returned by "<<researcher_name << "."<<std::endl;
    }

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    if(count<2) return;
    std::string researcher_name= tokens[1];

    ResearcherNode* researcher_node= researcherTree.findResearcher(researcher_name);
    if(!researcher_node){
        std::cout<<"Error: Researcher "<<researcher_name << " not found." << std::endl;
        return;}

    std::cout <<researcher_name<<" is supervising " <<researcher_node->data.numAssigned<<" artifacts." <<std::endl;}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count) {
    if(count<2) return;
    int min_rarity = std::stoi(tokens[1]);
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count) {
    artifactTree.printUnassigned();
}

void ArtifactManager::handlePrintStats(const std::string tokens[], int count)
{
    int total_arts= artifactTree.getArtifactCount();
    int total_res= researcherTree.getResearcherCount();

    std::cout <<"Total Artifacts: " << total_arts<<std::endl;
    std::cout<<"Total Researchers: "<<total_res <<std::endl;

    if(total_arts>0)
        std::cout << "Average Rarity: "<<(artifactTree.getTotalRarity()/total_arts) << std::endl;
    if(total_res> 0)
        std::cout<<"Average Load: "<<(float)researcherTree.getTotalLoad() /total_res << std::endl;

    std::cout<< "Researcher List (Pre-order):"<<std::endl;
    researcherTree.traversePreOrderForStats();

    std::cout<< "Artifact List (Post-order):"<< std::endl;
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Expected: CLEAR
    // Clear both trees and print confirmation message.
    artifactTree.clear();
    researcherTree.clear();
    std::cout<<"All data cleared."<<std::endl;
}
