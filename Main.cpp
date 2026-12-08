#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include <vector>
#include <cmath>
#include <utility>

using namespace std;

// Athlete profile
struct Athlete
{
string name;
int age;
string gender;
string event;
double personalBest;
string goal;
};

// Function declarations
void registerAthlete();
void viewAthletes();
void findTrainingPartners();
vector<Athlete> loadAthletes();
string toLowerCase(string text);
bool isValidField(string text);

// Main menu
int main()
{
int choice = 0;

cout << "=====================================\n";
cout << " WELCOME TO TRAINMATCH\n";
cout << "=====================================\n";

while (choice != 3)
{
cout << "\n========== MAIN MENU ==========\n";
cout << "1. Register Athlete\n";
cout << "2. View All Athletes\n";
cout << "3. Exit\n";
cout << "4. Find Training Partners\n";
cout << "Enter your choice: ";

if (!(cin >> choice))
{
cout << "\nInvalid input. Enter a number.\n";
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
continue;
}

cin.ignore(numeric_limits<streamsize>::max(), '\n');

switch (choice)
{
case 1:
registerAthlete();
break;

case 2:
viewAthletes();
break;

case 3:
cout << "\nThank you for using TrainMatch!\n";
break;

case 4:
findTrainingPartners();
break;

default:
cout << "\nInvalid choice. Please choose 1, 2, 3, or 4.\n";
}
}

return 0;
}

// Convert text to lowercase
string toLowerCase(string text)
{
transform(text.begin(), text.end(), text.begin(),
[](unsigned char c)
{
return static_cast<char>(tolower(c));
});

return text;
}

// Check that information does not contain the file separator
bool isValidField(string text)
{
return text.find('|') == string::npos;
}

// Load athlete profiles from athletes.txt
vector<Athlete> loadAthletes()
{
vector<Athlete> athletes;
ifstream file("athletes.txt");

if (!file.is_open())
{
return athletes;
}

string line;

while (getline(file, line))
{
stringstream ss(line);

Athlete athlete;
string age;
string personalBest;

if (!getline(ss, athlete.name, '|') ||
!getline(ss, age, '|') ||
!getline(ss, athlete.gender, '|') ||
!getline(ss, athlete.event, '|') ||
!getline(ss, personalBest, '|'))
{
continue;
}

try
{
athlete.age = stoi(age);
athlete.personalBest = stod(personalBest);
}
catch (...)
{
continue;
}

// Read the training goal if one exists
if (!getline(ss, athlete.goal))
{
athlete.goal = "Not specified";
}

if (athlete.goal.empty())
{
athlete.goal = "Not specified";
}

athletes.push_back(athlete);
}

file.close();

return athletes;
}

// Register a new athlete
void registerAthlete()
{
Athlete athlete;

cout << "\n========== ATHLETE REGISTRATION ==========\n";

cout << "Enter athlete name: ";
getline(cin, athlete.name);

if (athlete.name.empty() || !isValidField(athlete.name))
{
cout << "Invalid name. Please try again.\n";
return;
}

cout << "Enter age: ";

while (!(cin >> athlete.age) || athlete.age <= 0)
{
cout << "Enter a valid age: ";
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

cin.ignore(numeric_limits<streamsize>::max(), '\n');

cout << "Enter gender: ";
getline(cin, athlete.gender);

cout << "Enter track event (60m, 100m, 200m, etc.): ";
getline(cin, athlete.event);

cout << "Enter personal best time in seconds: ";

while (!(cin >> athlete.personalBest) ||
!isfinite(athlete.personalBest) ||
athlete.personalBest <= 0)
{
cout << "Enter a valid time: ";
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

cin.ignore(numeric_limits<streamsize>::max(), '\n');

cout << "\n========== TRAINING GOAL ==========\n";
cout << "Examples:\n";
cout << "Improve speed\n";
cout << "Build endurance\n";
cout << "Improve technique\n";
cout << "Prepare for competition\n";
cout << "Find a training partner\n";

cout << "\nEnter training goal: ";
getline(cin, athlete.goal);

if (athlete.gender.empty() ||
athlete.event.empty() ||
athlete.goal.empty() ||
!isValidField(athlete.gender) ||
!isValidField(athlete.event) ||
!isValidField(athlete.goal))
{
cout << "\nInvalid information. Please try again.\n";
return;
}

ofstream file("athletes.txt", ios::app);

if (!file.is_open())
{
cout << "\nError: Could not open athletes.txt.\n";
return;
}

file << athlete.name << "|"
<< athlete.age << "|"
<< athlete.gender << "|"
<< athlete.event << "|"
<< fixed << setprecision(2) << athlete.personalBest << "|"
<< athlete.goal << "\n";

file.close();

cout << "\nAthlete registered successfully!\n";
}

// Display all registered athletes
void viewAthletes()
{
vector<Athlete> athletes = loadAthletes();

cout << "\n========== REGISTERED ATHLETES ==========\n";

if (athletes.empty())
{
cout << "No athlete records found.\n";
return;
}

for (const Athlete& athlete : athletes)
{
cout << "\nName: " << athlete.name;
cout << "\nAge: " << athlete.age;
cout << "\nGender: " << athlete.gender;
cout << "\nEvent: " << athlete.event;
cout << "\nPersonal Best: "
<< athlete.personalBest << " seconds";
cout << "\nTraining Goal: " << athlete.goal;
cout << "\n-----------------------------------\n";
}

cout << "\nTotal athletes registered: "
<< athletes.size() << "\n";
}

// Find potential training partners
void findTrainingPartners()
{
vector<Athlete> athletes = loadAthletes();

cout << "\n========== FIND TRAINING PARTNERS ==========\n";

if (athletes.size() < 2)
{
cout << "You need at least two athlete profiles to find partners.\n";
return;
}

string athleteName;

cout << "Enter your registered athlete name: ";
getline(cin, athleteName);

int profileIndex = -1;

// Find the athlete's profile
for (int i = 0; i < static_cast<int>(athletes.size()); i++)
{
if (toLowerCase(athletes[i].name) ==
toLowerCase(athleteName))
{
profileIndex = i;
break;
}
}

if (profileIndex == -1)
{
cout << "\nAthlete profile not found.\n";
return;
}

Athlete currentAthlete = athletes[profileIndex];

cout << "\n========== YOUR PROFILE ==========\n";
cout << "Name: " << currentAthlete.name << "\n";
cout << "Event: " << currentAthlete.event << "\n";
cout << "Personal Best: "
<< currentAthlete.personalBest << " seconds\n";
cout << "Training Goal: " << currentAthlete.goal << "\n";

string searchEvent;

cout << "\nEnter an event to search for, or type ALL to search every event: ";
getline(cin, searchEvent);

string searchChoice = toLowerCase(searchEvent);

// Allow several ways to search all events
bool searchAll =
(searchChoice == "all" ||
searchChoice == "all events" ||
searchChoice == "any event");

vector<pair<Athlete, double>> matches;

// Compare the selected athlete with other profiles
for (const Athlete& partner : athletes)
{
// Skip the athlete's own profile
if (toLowerCase(partner.name) ==
toLowerCase(currentAthlete.name))
{
continue;
}

// If a specific event was selected, filter by that event
if (!searchAll &&
toLowerCase(partner.event) != searchChoice)
{
continue;
}

double score = 0;

bool sameEvent =
toLowerCase(currentAthlete.event) ==
toLowerCase(partner.event);

bool sameGoal =
toLowerCase(currentAthlete.goal) ==
toLowerCase(partner.goal);

// Same event earns 40 points
if (sameEvent)
{
score += 40;

// Compare performance times only for the same event
double difference =
abs(currentAthlete.personalBest -
partner.personalBest);

double relativeDifference =
difference / currentAthlete.personalBest;

double timeScore =
30 * (1.0 - relativeDifference);

if (timeScore < 0)
{
timeScore = 0;
}

score += timeScore;
}

// Same training goal earns 30 points
if (sameGoal &&
toLowerCase(currentAthlete.goal) != "not specified")
{
score += 30;
}

matches.push_back(make_pair(partner, score));
}

// Sort potential partners from highest score to lowest score
sort(matches.begin(), matches.end(),
[](const pair<Athlete, double>& a,
const pair<Athlete, double>& b)
{
return a.second > b.second;
});

cout << "\n========== MATCHING ATHLETES ==========\n";

if (matches.empty())
{
cout << "No athletes found for your search.\n";
return;
}

// Display matching athlete profiles
for (const auto& match : matches)
{
const Athlete& partner = match.first;

cout << "\nAthlete: " << partner.name;
cout << "\nAge: " << partner.age;
cout << "\nGender: " << partner.gender;
cout << "\nEvent: " << partner.event;
cout << "\nPersonal Best: "
<< partner.personalBest << " seconds";
cout << "\nTraining Goal: " << partner.goal;

cout << "\nCompatibility Score: "
<< fixed << setprecision(1)
<< match.second << "/100";

if (toLowerCase(partner.event) !=
toLowerCase(currentAthlete.event))
{
cout << "\nNote: Different events. Performance times were not compared.";
}

cout << "\n-----------------------------------\n";
}

cout << "\nTotal potential partners found: "
<< matches.size() << "\n";
}