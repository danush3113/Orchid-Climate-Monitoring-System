#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

const int NUM_DAYS = 30;
const double MIN_DAY_TEMP = 70.0;
const double MAX_DAY_TEMP = 80.0;
const double IDEAL_NIGHT_TEMP = 60.0;
const double MIN_NIGHT_TEMP = 55.0;

double dayTemperatures[NUM_DAYS];
double nightTemperatures[NUM_DAYS];

void EnterTemperatures();
void SaveTemperatures();
void LoadTemperatures();
void CalculateFluctuation();
void AverageFluctuation();
void FindMaxMinTemperatures();
void AverageTemperatures();
void TemperatureSuitability();
void ConvertToCelsius();
double CelsiusToFahrenheit(double celsius);

int main() {
    int choice;
    do {
        cout << "\n==== Orchid Climate Monitoring System ====\n";
        cout << "1. Enter day and night temperatures\n";
        cout << "2. Calculate daily temperature fluctuation\n";
        cout << "3. Calculate average temperature fluctuation\n";
        cout << "4. Find maximum and minimum temperatures\n";
        cout << "5. Calculate average day and night temperatures\n";
        cout << "6. Analyze temperature suitability for orchids\n";
        cout << "7. Convert temperatures from Celsius to Fahrenheit\n";
        cout << "8. Exit\n";
        cout << "==========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: EnterTemperatures(); break;
            case 2: CalculateFluctuation(); break;
            case 3: AverageFluctuation(); break;
            case 4: FindMaxMinTemperatures(); break;
            case 5: AverageTemperatures(); break;
            case 6: TemperatureSuitability(); break;
            case 7: ConvertToCelsius(); break;
            case 8: cout << "\nExiting program. Goodbye!\n"; break;
            default: cout << "\nInvalid choice. Please select again.\n";
        }
    } while (choice != 8);

    return 0;
}

void EnterTemperatures() {
    ofstream outFile("temperature_data.txt");
    if (outFile.is_open()) {
        outFile << fixed << setprecision(2);
        for (int i = 0; i < NUM_DAYS; ++i) {
            cout << "\nDay " << i + 1 << ":\n";
            cout << "  Enter Daytime Temperature (°F): ";
            cin >> dayTemperatures[i];
            cout << "  Enter Nighttime Temperature (°F): ";
            cin >> nightTemperatures[i];
            outFile << dayTemperatures[i] << " " << nightTemperatures[i] << "\n";
        }
        outFile.close();
        cout << "\nTemperatures have been recorded in 'temperature_data.txt'.\n";
    } else {
        cout << "\nFailed to open file for writing.\n";
    }
}

void LoadTemperatures() {
    ifstream inFile("temperature_data.txt");
    if (inFile.is_open()) {
        for (int i = 0; i < NUM_DAYS && inFile >> dayTemperatures[i] >> nightTemperatures[i]; ++i) {}
        inFile.close();
    } else {
        cout << "\nFailed to open file for reading.\n";
    }
}

void CalculateFluctuation() {
    LoadTemperatures();
    cout << "\n--- Daily Temperature Fluctuation ---\n";
    for (int i = 0; i < NUM_DAYS; ++i) {
        double fluctuation = dayTemperatures[i] - nightTemperatures[i];
        cout << "Day " << setw(2) << i + 1 << ": " "Fluctuation: " << setw(6) << fluctuation << " °F\n";
    }
    cout << "--------------------------------------\n";
}

void AverageFluctuation() {
    LoadTemperatures();
    double totalFluctuation = 0.0;
    for (int i = 0; i < NUM_DAYS; ++i) {
        totalFluctuation += (dayTemperatures[i] - nightTemperatures[i]);
    }
    double averageFluctuation = totalFluctuation / NUM_DAYS;
    cout << "\nAverage Temperature Fluctuation: " << averageFluctuation << " °F\n";
}

void FindMaxMinTemperatures() {
    LoadTemperatures();
    double maxDayTemp = dayTemperatures[0], minDayTemp = dayTemperatures[0];
    double maxNightTemp = nightTemperatures[0], minNightTemp = nightTemperatures[0];

    for (int i = 1; i < NUM_DAYS; ++i) {
        if (dayTemperatures[i] > maxDayTemp) maxDayTemp = dayTemperatures[i];
        if (dayTemperatures[i] < minDayTemp) minDayTemp = dayTemperatures[i];
        if (nightTemperatures[i] > maxNightTemp) maxNightTemp = nightTemperatures[i];
        if (nightTemperatures[i] < minNightTemp) minNightTemp = nightTemperatures[i];
    }

    cout << "\n--- Max & Min Temperatures ---\n";
    cout << "Max Day Temp:   " << maxDayTemp << " °F\n";
    cout << "Min Day Temp:   " << minDayTemp << " °F\n";
    cout << "Max Night Temp: " << maxNightTemp << " °F\n";
    cout << "Min Night Temp: " << minNightTemp << " °F\n";
    cout << "--------------------------------\n";
}

void AverageTemperatures() {
    LoadTemperatures();
    double totalDayTemp = 0.0, totalNightTemp = 0.0;
    for (int i = 0; i < NUM_DAYS; ++i) {
        totalDayTemp += dayTemperatures[i];
        totalNightTemp += nightTemperatures[i];
    }
    double averageDayTemp = totalDayTemp / NUM_DAYS;
    double averageNightTemp = totalNightTemp / NUM_DAYS;

    cout << "\n--- Average Temperatures ---\n";
    cout << "Average Day Temp:   " << averageDayTemp << " °F\n";
    cout << "Average Night Temp: " << averageNightTemp << " °F\n";
    cout << "--------------------------------\n";
}

void TemperatureSuitability() {
    LoadTemperatures();
    int suitableDays = 0;
    for (int i = 0; i < NUM_DAYS; ++i) {
        if ((dayTemperatures[i] >= MIN_DAY_TEMP && dayTemperatures[i] <= MAX_DAY_TEMP) &&
            (nightTemperatures[i] >= MIN_NIGHT_TEMP && nightTemperatures[i] <= IDEAL_NIGHT_TEMP)) {
            suitableDays++;
        }
    }
    cout << "\n--- Temperature Suitability for Orchids ---\n";
    cout << "Suitable Days: " << suitableDays << " out of " << NUM_DAYS << " days.\n";
    cout << "--------------------------------------------\n";
}

void ConvertToCelsius() {
    double celsius;
    cout << "\nEnter temperature in Celsius: ";
    cin >> celsius;
    double fahrenheit = CelsiusToFahrenheit(celsius);
    cout << fixed << setprecision(2);
    cout << celsius << " °C is " << fahrenheit << " °F.\n";
}

double CelsiusToFahrenheit(double celsius) {
    return celsius * 9.0 / 5.0 + 32.0;
}

