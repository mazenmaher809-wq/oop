// AI Symptom Analyzer implementation
#include "AISymptomAnalyzer.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <random>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

AISymptomAnalyzer::AISymptomAnalyzer() {
    initializeMedicalDatabase();
    initializeSymptomQuestions();
}

void AISymptomAnalyzer::initializeMedicalDatabase() {
    medicalDatabase = {
        {
            "Heart Attack",
            {"chest pain", "heart attack", "cardiac", "myocardial"},
            {"chest pain", "shortness of breath", "arm pain", "jaw pain", "sweating", "nausea"},
            95,
            "critical"
        },
        {
            "Stroke",
            {"stroke", "brain", "neurological", "cerebral"},
            {"facial droop", "slurred speech", "weakness", "numbness", "vision problems", "confusion"},
            90,
            "critical"
        },
        {
            "Severe Bleeding",
            {"bleeding", "hemorrhage", "blood loss", "wound"},
            {"heavy bleeding", "deep wound", "blood loss", "dizziness", "fainting"},
            85,
            "critical"
        },
        {
            "Respiratory Distress",
            {"breathing", "respiratory", "lungs", "oxygen"},
            {"difficulty breathing", "shortness of breath", "wheezing", "chest tightness", "cough"},
            80,
            "urgent"
        },
        {
            "Fracture",
            {"fracture", "broken", "bone", "injury"},
            {"broken bone", "swelling", "deformity", "pain", "inability to move"},
            60,
            "urgent"
        },
        {
            "High Blood Pressure",
            {"hypertension", "high blood pressure", "elevated"},
            {"headache", "dizziness", "blurred vision", "chest pain"},
            50,
            "delayed"
        },
        {
            "Fever",
            {"fever", "temperature", "infection", "illness"},
            {"fever", "chills", "sweating", "headache", "body aches"},
            40,
            "delayed"
        },
        {
            "Minor Injury",
            {"minor", "small", "simple", "mild"},
            {"cut", "bruise", "sprain", "minor pain"},
            20,
            "minimal"
        }
    };
}

void AISymptomAnalyzer::initializeSymptomQuestions() {
    symptomQuestions = {
        {"chest", {"Where exactly is the chest pain?", "Does the pain radiate to your arm or jaw?", "Are you sweating or nauseous?"}},
        {"breathing", {"Are you having difficulty breathing right now?", "Can you speak in full sentences?", "Do you have wheezing or coughing?"}},
        {"head", {"Do you have a headache?", "Are you experiencing dizziness or confusion?", "Any vision problems?"}},
        {"pain", {"Where is the pain located?", "On a scale of 1-10, how severe is the pain?", "When did the pain start?"}},
        {"bleeding", {"Where are you bleeding from?", "How much blood have you lost?", "Can you stop the bleeding?"}},
        {"fall", {"Did you hit your head?", "Did you lose consciousness?", "Can you move all your limbs?"}},
        {"general", {"What are your main symptoms?", "When did they start?", "Have you had similar symptoms before?"}}
    };
}

std::string AISymptomAnalyzer::normalizeText(const std::string& text) {
    std::string normalized = text;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
    
    // Remove punctuation
    normalized.erase(std::remove_if(normalized.begin(), normalized.end(), 
                                   [](char c) { return std::ispunct(c) && c != '\''; }), 
                    normalized.end());
    
    // Remove extra spaces
    normalized.erase(std::unique(normalized.begin(), normalized.end(),
                                [](char a, char b) { return a == ' ' && b == ' '; }),
                    normalized.end());
    
    return normalized;
}

std::vector<std::string> AISymptomAnalyzer::extractKeywords(const std::string& input) {
    std::vector<std::string> keywords;
    std::string normalized = normalizeText(input);
    std::stringstream ss(normalized);
    std::string word;
    
    while (ss >> word) {
        if (word.length() > 2) { // Only keep words longer than 2 characters
            keywords.push_back(word);
        }
    }
    
    return keywords;
}

double AISymptomAnalyzer::calculateConditionMatch(const MedicalCondition& condition, 
                                                 const std::vector<std::string>& symptoms,
                                                 const VitalSigns& vitals) {
    double symptomScore = 0.0;
    double vitalScore = 0.0;
    
    // Calculate symptom match score
    for (const auto& symptom : symptoms) {
        for (const auto& condSymptom : condition.symptoms) {
            if (symptom.find(condSymptom) != std::string::npos || 
                condSymptom.find(symptom) != std::string::npos) {
                symptomScore += 1.0;
                break;
            }
        }
    }
    
    symptomScore = symptomScore / condition.symptoms.size();
    
    // Calculate vital signs score
    if (condition.urgencyLevel == "critical") {
        if (vitals.bloodPressureSystolic > 180 || vitals.bloodPressureSystolic < 90) vitalScore += 0.3;
        if (vitals.oxygenLevel < 90) vitalScore += 0.4;
        if (vitals.temperature > 39.0 || vitals.temperature < 35.0) vitalScore += 0.3;
    } else if (condition.urgencyLevel == "urgent") {
        if (vitals.bloodPressureSystolic > 160 || vitals.bloodPressureSystolic < 100) vitalScore += 0.2;
        if (vitals.oxygenLevel < 95) vitalScore += 0.3;
        if (vitals.temperature > 38.5 || vitals.temperature < 35.5) vitalScore += 0.2;
    }
    
    // Combine scores with weights
    double totalScore = (symptomScore * 0.7) + (vitalScore * 0.3);
    
    // Apply condition severity factor
    totalScore *= (condition.severityScore / 100.0);
    
    return std::min(totalScore, 1.0);
}

std::string AISymptomAnalyzer::determineUrgency(const MedicalCondition& condition, const VitalSigns& vitals) {
    // Base urgency from condition
    std::string urgency = condition.urgencyLevel;
    
    // Upgrade urgency based on vital signs
    if (vitals.bloodPressureSystolic < 80 || vitals.oxygenLevel < 85 || 
        vitals.temperature > 40.0 || vitals.temperature < 34.0) {
        urgency = "critical";
    } else if ((vitals.bloodPressureSystolic < 100 || vitals.oxygenLevel < 92) && 
               urgency != "critical") {
        urgency = "urgent";
    }
    
    return urgency;
}

DiagnosticResult AISymptomAnalyzer::analyzeSymptoms(const std::vector<std::string>& symptoms, 
                                                    const VitalSigns& vitals) {
    std::vector<std::pair<MedicalCondition, double>> matches;
    
    for (const auto& condition : medicalDatabase) {
        double score = calculateConditionMatch(condition, symptoms, vitals);
        if (score > 0.2) { // Only consider conditions with >20% match
            matches.push_back({condition, score});
        }
    }
    
    // Sort by score
    std::sort(matches.begin(), matches.end(), 
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    DiagnosticResult result;
    
    if (!matches.empty()) {
        const auto& bestMatch = matches[0];
        result.primaryCondition = bestMatch.first.name;
        result.confidenceScore = bestMatch.second;
        result.urgencyLevel = determineUrgency(bestMatch.first, vitals);
        
        // Add secondary conditions
        for (size_t i = 1; i < std::min(matches.size(), size_t(3)); ++i) {
            if (matches[i].second > 0.3) {
                result.secondaryConditions.push_back(matches[i].first.name);
            }
        }
        
        // Generate recommended action
        if (result.urgencyLevel == "critical") {
            result.recommendedAction = "IMMEDIATE MEDICAL ATTENTION REQUIRED - Call emergency services";
        } else if (result.urgencyLevel == "urgent") {
            result.recommendedAction = "URGENT MEDICAL EVALUATION NEEDED - Emergency department within 1 hour";
        } else if (result.urgencyLevel == "delayed") {
            result.recommendedAction = "Medical evaluation recommended within 4-6 hours";
        } else {
            result.recommendedAction = "Routine medical evaluation recommended";
        }
    } else {
        result.primaryCondition = "Unknown";
        result.confidenceScore = 0.0;
        result.urgencyLevel = "minimal";
        result.recommendedAction = "Further evaluation needed";
    }
    
    return result;
}

DiagnosticResult AISymptomAnalyzer::analyzePatient(const Patient& patient) {
    std::vector<std::string> symptomDescriptions;
    for (const auto& symptom : patient.getSymptoms()) {
        symptomDescriptions.push_back(normalizeText(symptom.description));
    }
    
    return analyzeSymptoms(symptomDescriptions, patient.getVitalSigns());
}

std::vector<std::string> AISymptomAnalyzer::generateFollowUpQuestions(const std::vector<std::string>& initialSymptoms) {
    std::vector<std::string> questions;
    
    // Find relevant question categories based on symptoms
    for (const auto& symptom : initialSymptoms) {
        std::string normalized = normalizeText(symptom);
        
        for (const auto& [category, categoryQuestions] : symptomQuestions) {
            if (normalized.find(category) != std::string::npos) {
                for (const auto& question : categoryQuestions) {
                    questions.push_back(question);
                }
                break;
            }
        }
    }
    
    // If no specific questions found, use general questions
    if (questions.empty()) {
        for (const auto& question : symptomQuestions["general"]) {
            questions.push_back(question);
        }
    }
    
    return questions;
}

std::string AISymptomAnalyzer::askPatientQuestions() {
    std::cout << "\n=== AI Symptom Analysis ===" << std::endl;
    std::cout << "I'll help you evaluate your symptoms. Please describe what you're experiencing." << std::endl;
    std::cout << "Include details like: pain location, breathing difficulties, bleeding, etc." << std::endl;
    std::cout << "\nYour symptoms: ";
    
    std::string input;
    std::getline(std::cin, input);
    
    std::vector<std::string> symptoms = extractKeywords(input);
    std::vector<std::string> questions = generateFollowUpQuestions(symptoms);
    
    if (!questions.empty()) {
        std::cout << "\nI need to ask a few follow-up questions:" << std::endl;
        std::string allResponses;
        
        for (const auto& question : questions) {
            std::cout << "\n" << question << std::endl;
            std::cout << "Response: ";
            std::string response;
            std::getline(std::cin, response);
            allResponses += response + " ";
        }
        
        return allResponses;
    }
    
    return input;
}

std::vector<std::string> AISymptomAnalyzer::processPatientResponses(const std::string& responses) {
    return extractKeywords(responses);
}

std::vector<MedicalCondition> AISymptomAnalyzer::findPotentialConditions(const std::vector<std::string>& symptoms) {
    std::vector<MedicalCondition> potentialConditions;
    
    for (const auto& condition : medicalDatabase) {
        double score = 0.0;
        for (const auto& symptom : symptoms) {
            for (const auto& keyword : condition.keywords) {
                if (symptom.find(keyword) != std::string::npos) {
                    score += 0.5;
                }
            }
            for (const auto& condSymptom : condition.symptoms) {
                if (symptom.find(condSymptom) != std::string::npos || 
                    condSymptom.find(symptom) != std::string::npos) {
                    score += 1.0;
                }
            }
        }
        
        if (score > 1.0) {
            potentialConditions.push_back(condition);
        }
    }
    
    return potentialConditions;
}

DiagnosticResult AISymptomAnalyzer::getMostLikelyCondition(const std::vector<MedicalCondition>& conditions,
                                                           const VitalSigns& vitals) {
    DiagnosticResult result;
    
    if (conditions.empty()) {
        result.primaryCondition = "Unknown";
        result.confidenceScore = 0.0;
        result.urgencyLevel = "minimal";
        result.recommendedAction = "Further evaluation needed";
        return result;
    }
    
    // Find best match based on vital signs and severity
    double bestScore = 0.0;
    MedicalCondition bestCondition = conditions[0];
    
    for (const auto& condition : conditions) {
        double score = calculateConditionMatch(condition, 
                                              extractKeywords(condition.name), 
                                              vitals);
        if (score > bestScore) {
            bestScore = score;
            bestCondition = condition;
        }
    }
    
    result.primaryCondition = bestCondition.name;
    result.confidenceScore = bestScore;
    result.urgencyLevel = determineUrgency(bestCondition, vitals);
    
    if (result.urgencyLevel == "critical") {
        result.recommendedAction = "IMMEDIATE MEDICAL ATTENTION REQUIRED";
    } else if (result.urgencyLevel == "urgent") {
        result.recommendedAction = "URGENT MEDICAL EVALUATION NEEDED";
    } else {
        result.recommendedAction = "Medical evaluation recommended";
    }
    
    return result;
}

void AISymptomAnalyzer::displayDiagnosticResult(const DiagnosticResult& result) const {
    std::cout << "\n=== AI Diagnostic Result ===" << std::endl;
    std::cout << "Primary Condition: " << result.primaryCondition << std::endl;
    std::cout << "Confidence Score: " << std::fixed << setprecision(2) 
              << (result.confidenceScore * 100) << "%" << std::endl;
    std::cout << "Urgency Level: " << result.urgencyLevel << std::endl;
    std::cout << "Recommended Action: " << result.recommendedAction << std::endl;
    
    if (!result.secondaryConditions.empty()) {
        std::cout << "\nPossible Secondary Conditions:" << std::endl;
        for (const auto& condition : result.secondaryConditions) {
            std::cout << "- " << condition << std::endl;
        }
    }
}

std::string AISymptomAnalyzer::getDiagnosticReport(const DiagnosticResult& result) const {
    std::string report = "DIAGNOSTIC REPORT\n";
    report += "==================\n";
    report += "Primary Condition: " + result.primaryCondition + "\n";
    
    report += "Confidence: " + std::to_string(static_cast<int>(result.confidenceScore * 100.0)) + "%\n";
    
    report += "Urgency: " + result.urgencyLevel + "\n";
    report += "Action: " + result.recommendedAction + "\n";
    
    if (!result.secondaryConditions.empty()) {
        report += "\nSecondary Conditions:\n";
        for (const auto& condition : result.secondaryConditions) {
            report += "- " + condition + "\n";
        }
    }
    
    return report;
}

void AISymptomAnalyzer::addCustomCondition(const MedicalCondition& condition) {
    medicalDatabase.push_back(condition);
}

void AISymptomAnalyzer::updateDiagnosticAccuracy(const std::string& condition, bool wasCorrect) {
    // In a real AI system, this would update machine learning models
    // For this simulation, we'll just acknowledge the feedback
    std::cout << "Diagnostic accuracy updated for: " << condition 
              << " (Correct: " << (wasCorrect ? "Yes" : "No") << ")" << std::endl;
}

double AISymptomAnalyzer::getConfidenceForCondition(const std::string& condition) const {
    // In a real AI system, this would return actual confidence metrics
    // For simulation, return a reasonable default
    for (const auto& medCondition : medicalDatabase) {
        if (medCondition.name == condition) {
            return 0.8; // 80% default confidence
        }
    }
    return 0.5; // 50% for unknown conditions
}
