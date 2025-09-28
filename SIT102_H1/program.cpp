#include "splashkit.h"
#include <fstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// Formatting Helpers 
string format_int(double v)
{
    return to_string((int)round(v));
}

string format_double(double v, int decimals)
{
    string s = to_string(v);
    size_t dot = s.find(".");
    if (dot != string::npos && decimals >= 0)
    {
        return s.substr(0, dot + 1 + decimals);
    }
    return s;
}

// Input Validation 
double get_double(const string &prompt, double min_val, double max_val)
{
    double value = 0;
    bool valid = false;
    while (!valid)
    {
        write(prompt);
        try
        {
            value = stod(read_line());
            if (value >= min_val && value <= max_val)
                valid = true;
            else
                write_line("Please enter a value between " + to_string(min_val) + " and " + to_string(max_val));
        }
        catch (...)
        {
            write_line("Invalid input. Please try again.");
        }
    }
    return value;
}

int get_int(const string &prompt, int min_val, int max_val)
{
    int value = 0;
    bool valid = false;
    while (!valid)
    {
        write(prompt);
        try
        {
            value = stoi(read_line());
            if (value >= min_val && value <= max_val)
                valid = true;
            else
                write_line("Please enter a number between " + to_string(min_val) + " and " + to_string(max_val));
        }
        catch (...)
        {
            write_line("Invalid input. Please enter a number.");
        }
    }
    return value;
}

string normalize_sex(string input)
{
    string s = to_lowercase(input);
    if (s == "male" || s == "m") return "Male";
    if (s == "female" || s == "f") return "Female";
    return input;
}

// Person
class Person
{
public:
    string name;
    string sex;
    int age;
    double weight;
    double height;
    double activityFactor;

    Person(string n = "", int a = 0, string s = "", double w = 0, double h = 0, double af = 1.2)
    {
        name = n;
        age = a;
        sex = s;
        weight = w;
        height = h;
        activityFactor = af;
    }

    double bmi() const { return weight / pow(height / 100.0, 2); }
    double bodyFat() const
    {
        if (sex == "Male") return 1.2 * bmi() + 0.23 * age - 16.2;
        return 1.2 * bmi() + 0.23 * age - 5.4;
    }
    double bmr() const
    {
        if (sex == "Male") return 10 * weight + 6.25 * height - 5 * age + 5;
        return 10 * weight + 6.25 * height - 5 * age - 161;
    }
    double tdee() const { return bmr() * activityFactor; }

    string conclusion() const
    {
        string res = "";
        double bmi_val = bmi();
        double bf = bodyFat();
        double tdee_val = tdee();

        if (bmi_val < 18.5) res += "Underweight. ";
        else if (bmi_val < 25) res += "Normal. ";
        else if (bmi_val < 30) res += "Overweight. ";
        else res += "Obese. ";

        if (sex == "Male")
        {
            if (bf < 6) res += "Low body fat. ";
            else if (bf <= 24) res += "Healthy body fat. ";
            else res += "High body fat. ";
        }
        else
        {
            if (bf < 14) res += "Low body fat. ";
            else if (bf <= 31) res += "Healthy body fat. ";
            else res += "High body fat. ";
        }

        if (tdee_val < 1800) res += "Low calorie needs.";
        else if (tdee_val < 2500) res += "Moderate calorie needs.";
        else res += "High calorie needs.";

        return res;
    }
};

// Exercise
class Exercise
{
public:
    string name, muscleGroup;
    int sets, reps;
    string description;
    string difficulty;

    Exercise() {}
    Exercise(string n, string m, int s, int r, string d, string diff)
    {
        name = n;
        muscleGroup = m;
        sets = s;
        reps = r;
        description = d;
        difficulty = diff;
    }
};

// Workout
class Workout
{
public:
    string goal;
    Exercise routine[10];
    int routineCount;

    Workout() { routineCount = 0; }

    void generate(Exercise pool[], int poolSize, int count)
    {
        routineCount = 0;
        bool used[20];
        for (int i = 0; i < 20; i++) used[i] = false;

        for (int i = 0; i < count && i < poolSize; i++)
        {
            int idx;
            do {
                idx = rand() % poolSize;
            } while (used[idx]);
            used[idx] = true;
            routine[routineCount] = pool[idx];
            routineCount++;
        }
    }

    void saveToFile(const string &filename, Person user)
    {
        ofstream file(filename.c_str());
        if (!file.is_open()) return;

        struct Writer {
            ofstream &f;
            Writer(ofstream &stream) : f(stream) {}
            void write_line(string text) {
                f.write(text.c_str(), text.size());
                f.put('\n');
            }
        };
        Writer writer(file);

        writer.write_line("===== USER HEALTH REPORT =====");
        writer.write_line("User: " + user.name);
        writer.write_line("Age: " + to_string(user.age) + "  Sex: " + user.sex);
        writer.write_line("Weight: " + format_int(user.weight) + " kg");
        writer.write_line("Height: " + format_int(user.height) + " cm");
        writer.write_line("Activity Factor: " + format_double(user.activityFactor, 2));
        writer.write_line("BMI: " + format_double(user.bmi(), 3));
        writer.write_line("Body Fat %: " + format_double(user.bodyFat(), 3));
        writer.write_line("BMR: " + format_double(user.bmr(), 3) + " kcal/day");
        writer.write_line("TDEE: " + format_double(user.tdee(), 3) + " kcal/day");
        writer.write_line("Conclusion: " + user.conclusion());
        writer.write_line("");

        writer.write_line("===== WORKOUT PLAN =====");
        writer.write_line("Goal: " + goal);
        for (int i = 0; i < routineCount; i++)
        {
            Exercise ex = routine[i];
            writer.write_line("- " + ex.name + " (" + ex.muscleGroup + ") " +
                              to_string(ex.sets) + "x" + to_string(ex.reps));
            writer.write_line("  How to: " + ex.description);
            writer.write_line("  Difficulty: " + ex.difficulty);
            writer.write_line("");
        }
        file.close();
    }

    void loadFromFile(const string &filename)
    {
        ifstream file(filename.c_str());
        if (!file.is_open()) return;

        routineCount = 0;
        goal = "";

        string line;
        while (getline(file, line))
        {
            if (line.find("Goal: ") == 0)
            {
                goal = line.substr(6);
            }
            else if (line.find("- ") == 0)
            {
                Exercise ex;
                size_t openParen = line.find("(");
                size_t closeParen = line.find(")");
                size_t spaceX = line.find("x");

                if (openParen != string::npos && closeParen != string::npos && spaceX != string::npos)
                {
                    ex.name = line.substr(2, openParen - 3);
                    ex.muscleGroup = line.substr(openParen + 1, closeParen - openParen - 1);
                    ex.sets = stoi(line.substr(closeParen + 2, spaceX - (closeParen + 2)));
                    ex.reps = stoi(line.substr(spaceX + 1));

                    string desc, diff;
                    getline(file, desc);
                    getline(file, diff);
                    if (desc.find("How to: ") != string::npos)
                        ex.description = desc.substr(desc.find("How to: ") + 8);
                    if (diff.find("Difficulty: ") != string::npos)
                        ex.difficulty = diff.substr(diff.find("Difficulty: ") + 12);

                    routine[routineCount] = ex;
                    routineCount++;
                }
            }
        }
        file.close();
    }
};

// Chart Helpers
string bmi_state(double bmi)
{
    if (bmi < 18.5) return "You are Underweight";
    else if (bmi < 25) return "You are Normal weight";
    else if (bmi < 30) return "You are Overweight";
    return "You are Obese";
}

string bodyfat_state(double bf, string sex)
{
    if (sex == "Male")
    {
        if (bf < 6) return "Your body fat is Too Low";
        else if (bf <= 24) return "Your body fat is Healthy";
        return "Your body fat is High";
    }
    else
    {
        if (bf < 14) return "Your body fat is Too Low";
        else if (bf <= 31) return "Your body fat is Healthy";
        return "Your body fat is High";
    }
}

void draw_bmi_chart(double user_bmi, font f, int x, int y)
{
    int bar_width = 250;
    int bar_height = 20;
    fill_rectangle(COLOR_LIGHT_GRAY, x, y, bar_width, bar_height);

    int healthy_start = (int)((18.5 / 40.0) * bar_width);
    int healthy_end = (int)((24.9 / 40.0) * bar_width);
    fill_rectangle(COLOR_GREEN, x + healthy_start, y, healthy_end - healthy_start, bar_height);

    int user_pos = (int)((user_bmi / 40.0) * bar_width);
    fill_rectangle(COLOR_BLUE, x + user_pos, y - 5, 3, bar_height + 10);

    string title = "BMI (" + format_double(user_bmi, 3) + ")";
    draw_text(title, COLOR_BLACK, f, 18, x, y - 25, option_to_screen());
    draw_text(bmi_state(user_bmi), COLOR_BLACK, f, 16, x, y + 40, option_to_screen());
}

void draw_bodyfat_chart(double bf, string sex, font f, int x, int y)
{
    int bar_width = 250;
    int bar_height = 20;

    int low = (sex == "Male") ? 18 : 25;
    int high = (sex == "Male") ? 24 : 31;

    fill_rectangle(COLOR_LIGHT_GRAY, x, y, bar_width, bar_height);

    int healthy_start = (int)((low / 50.0) * bar_width);
    int healthy_end = (int)((high / 50.0) * bar_width);
    fill_rectangle(COLOR_GREEN, x + healthy_start, y, healthy_end - healthy_start, bar_height);

    int user_pos = (int)((bf / 50.0) * bar_width);
    fill_rectangle(COLOR_BLUE, x + user_pos, y - 5, 3, bar_height + 10);

    string title = "Body Fat % (" + format_double(bf, 3) + ")";
    draw_text(title, COLOR_BLACK, f, 18, x, y - 25, option_to_screen());
    draw_text(bodyfat_state(bf, sex), COLOR_BLACK, f, 16, x, y + 40, option_to_screen());
    draw_text("Green = Healthy range (BMI: 18.5 to 24.9, BF: 18 to 24% male / 25 to 31% female)", COLOR_GREEN, f, 14, x, y + 80, option_to_screen());
    draw_text("Blue = Your value", COLOR_BLUE, f, 14, x, y + 100, option_to_screen());
}

// GUI
void run_gui(Person user)
{
    open_window("Health & Fitness App", 1000, 700);
    load_font("roboto", "Roboto-Regular.ttf");
    font roboto = font_named("roboto");

    // Pools
    Exercise strengthPool[4] = { Exercise("Squat","Legs",5,5,"Stand with feet shoulder-width apart, lower, keep chest up.","Medium"),
                                 Exercise("Bench Press","Chest",5,5,"Lie on bench, grip bar wider than shoulders, push up.","Medium"),
                                 Exercise("Deadlift","Back",5,5,"Lift bar with straight back, hinge hips, lower carefully.","Hard"),
                                 Exercise("Pull-ups","Back/Arms",4,8,"Hang on bar, pull chin above, lower slowly.","Hard") };
    Exercise fatLossPool[5] = { Exercise("Burpees","Full Body",4,15,"Squat, kick legs back, return, jump explosively.","Hard"),
                                Exercise("HIIT","Cardio",5,30,"Alternate intense activity with rest.","Medium"),
                                Exercise("Mountain Climbers","Core",4,20,"Push-up position, drive knees to chest.","Medium"),
                                Exercise("Push-ups","Chest/Arms",4,12,"Lower chest to ground, push back up.","Easy"),
                                Exercise("Plank","Core",3,60,"Hold body straight on forearms and toes.","Easy") };
    Exercise endurancePool[4] = { Exercise("Running","Cardio",1,20,"Run steadily to build stamina.","Medium"),
                                  Exercise("Jog","Cardio",1,30,"Move at a comfortable pace.","Easy"),
                                  Exercise("Rowing","Back/Cardio",3,10,"Push legs, pull handle, return slowly.","Medium"),
                                  Exercise("Cycling","Legs/Cardio",1,20,"Pedal steadily to build endurance.","Easy") };

    Workout workout;
    bool inWorkout = false;
    bool generated = false;

    while (!quit_requested())
    {
        process_events();
        clear_screen(COLOR_WHITE);

        if (!inWorkout)
        {
            draw_text("User Health State", COLOR_BLUE, roboto, 28, 50, 40, option_to_screen());

            draw_text("Name: " + user.name, COLOR_BLACK, roboto, 20, 50, 80, option_to_screen());
            draw_text("Age: " + to_string(user.age), COLOR_BLACK, roboto, 20, 50, 110, option_to_screen());
            draw_text("Sex: " + user.sex, COLOR_BLACK, roboto, 20, 50, 140, option_to_screen());
            draw_text("Weight: " + format_int(user.weight) + " kg", COLOR_BLACK, roboto, 20, 50, 170, option_to_screen());
            draw_text("Height: " + format_int(user.height) + " cm", COLOR_BLACK, roboto, 20, 50, 200, option_to_screen());
            draw_text("Activity Factor: " + format_double(user.activityFactor, 2), COLOR_BLACK, roboto, 20, 50, 230, option_to_screen());

            draw_bmi_chart(user.bmi(), roboto, 50, 280);
            draw_bodyfat_chart(user.bodyFat(), user.sex, roboto, 50, 400);

            draw_text("BMR: " + format_double(user.bmr(), 3) + " kcal/day", COLOR_BLACK, roboto, 20, 50, 550, option_to_screen());
            draw_text("TDEE: " + format_double(user.tdee(), 3) + " kcal/day", COLOR_BLACK, roboto, 20, 50, 580, option_to_screen());
            draw_text("Conclusion: " + user.conclusion(), COLOR_BLACK, roboto, 20, 50, 610, option_to_screen());

            draw_text("Press W to go to Workout Engine", COLOR_DARK_GREEN, roboto, 22, 50, 650, option_to_screen());
            if (key_typed(W_KEY)) { inWorkout = true; generated = false; }
        }
        else
        {
            draw_text("Workout Recommendation Engine", COLOR_BLUE, roboto, 26, 50, 40, option_to_screen());
            draw_text("Press 1: Strength", COLOR_BLACK, roboto, 20, 50, 80, option_to_screen());
            draw_text("Press 2: Fat Loss", COLOR_BLACK, roboto, 20, 50, 120, option_to_screen());
            draw_text("Press 3: Endurance", COLOR_BLACK, roboto, 20, 50, 160, option_to_screen());
            draw_text("Press L: Load last saved plan", COLOR_BLACK, roboto, 20, 50, 200, option_to_screen());

            if (key_typed(NUM_1_KEY)) { workout.goal = "Strength"; workout.generate(strengthPool, 4, 3); generated = true; }
            if (key_typed(NUM_2_KEY)) { workout.goal = "Fat Loss"; workout.generate(fatLossPool, 5, 3); generated = true; }
            if (key_typed(NUM_3_KEY)) { workout.goal = "Endurance"; workout.generate(endurancePool, 4, 3); generated = true; }
            if (key_typed(L_KEY)) { workout.loadFromFile("workout_plans.txt"); generated = (workout.routineCount > 0); }

            if (generated)
            {
                int y = 240;
                draw_text("Workout for goal: " + workout.goal, COLOR_BLUE, roboto, 24, 50, y, option_to_screen());
                y += 40;
                for (int i = 0; i < workout.routineCount; i++)
                {
                    Exercise ex = workout.routine[i];
                    string line = ex.name + " (" + ex.muscleGroup + ") - " + to_string(ex.sets) + "x" + to_string(ex.reps);
                    draw_text(line, COLOR_BLACK, roboto, 20, 50, y, option_to_screen());
                    y += 25;
                    draw_text("How to: " + ex.description, COLOR_DARK_GRAY, roboto, 18, 70, y, option_to_screen());
                    y += 25;
                    draw_text("Difficulty: " + ex.difficulty, COLOR_RED, roboto, 18, 70, y, option_to_screen());
                    y += 40;
                }
                draw_text("Press S to Save | ESC to return", COLOR_DARK_GREEN, roboto, 20, 50, y + 10, option_to_screen());
                if (key_typed(S_KEY)) { workout.saveToFile("workout_plans.txt", user); }
            }
            if (key_typed(ESCAPE_KEY)) { inWorkout = false; }
        }
        refresh_screen(60);
    }
}

// Main
int main()
{
    srand(time(NULL));
    write_line("Welcome to the Health & Fitness App!");
    write("Full name: ");
    string uname = read_line();
    int age = get_int("Age (0 to 200): ", 0, 100);
    write("Sex (Male/Female): ");
    string sex = normalize_sex(read_line());
    double weight = get_double("Weight (0 to 300 kg): ", 0, 200);
    double height = get_double("Height (0 to 300 cm): ", 0, 300);
    double af = get_double("Activity factor (1.2 to 1.9): ", 1.2, 1.9);

    Person user(uname, age, sex, weight, height, af);
    run_gui(user);

    return 0;
}
