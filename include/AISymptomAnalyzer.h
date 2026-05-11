#ifndef AISYMPTOMANALYZER_H
#define AISYMPTOMANALYZER_H

#include "Patient.h"
#include <vector>
#include <map>
#include <string>

using namespace std;

struct MedicalCondition {
    std::string name;
    std::vector<std::string> keywords;
    std::vector<std::string> symptoms;
    int severityScore;
    std::string urgencyLevel;
};

struct DiagnosticResult {
    std::string primaryCondition;
    std::vector<std::string> secondaryConditions;
    double confidenceScore;
    std::string recommendedAction;
    std::string urgencyLevel;
};

class AISymptomAnalyzer {
private:
    std::vector<MedicalCondition> medicalDatabase;
    std::map<std::string, std::vector<std::string>> symptomQuestions;
    
    void initializeMedicalDatabase();
    void initializeSymptomQuestions();
    std::string normalizeText(const std::string& text);
    std::vector<std::string> extractKeywords(const std::string& input);
    double calculateConditionMatch(const MedicalCondition& condition, 
                                  const std::vector<std::string>& symptoms,
                                  const VitalSigns& vitals);
    std::string determineUrgency(const MedicalCondition& condition, const VitalSigns& vitals);
    
public:
    AISymptomAnalyzer();
    
    // Symptom analysis methods
    DiagnosticResult analyzeSymptoms(const std::vector<std::string>& symptoms, 
                                     const VitalSigns& vitals);
    DiagnosticResult analyzePatient(const Patient& patient);
    
    // Interactive questioning system
    std::vector<std::string> generateFollowUpQuestions(const std::vector<std::string>& initialSymptoms);
    std::string askPatientQuestions();
    std::vector<std::string> processPatientResponses(const std::string& responses);
    
    // Diagnostic methods
    std::vector<MedicalCondition> findPotentialConditions(const std::vector<std::string>& symptoms);
    DiagnosticResult getMostLikelyCondition(const std::vector<MedicalCondition>& conditions,
                                           const VitalSigns& vitals);
    
    // Utility methods
    void displayDiagnosticResult(const DiagnosticResult& result) const;
    std::string getDiagnosticReport(const DiagnosticResult& result) const;
    void addCustomCondition(const MedicalCondition& condition);
    
    // AI learning simulation
    void updateDiagnosticAccuracy(const std::string& condition, bool wasCorrect);
    double getConfidenceForCondition(const std::string& condition) const;
};

#endif // AISYMPTOMANALYZER_H
