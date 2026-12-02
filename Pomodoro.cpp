#include <iostream>
#include <unistd.h>

using namespace std;

/***
 * Function to send a desktop notification to the user.
 */
void notifyUser(const string &title, const string &message = "Work session complete!") {
    string command = "notify-send \"" + title + "\" \"" + message + "\"";
    system(command.c_str());
}

int main (int argc, char *argv[]) {
    int workMinutesDuration, workSecondsDuration;
    string workDuration = argv[1];

    // Parse the work duration (assuming format is "MM:SS")
    size_t colonPos = workDuration.find(':');
    workMinutesDuration = stoi(workDuration.substr(0, colonPos));
    workSecondsDuration = stoi(workDuration.substr(colonPos + 1));

    int totalWorkDuration = workMinutesDuration * 60 + workSecondsDuration;

    cout << "\r\033[2KStarting work session for " << workMinutesDuration << " minutes and " << workSecondsDuration << " seconds." << flush;

    for (int i = totalWorkDuration; i > 0; i--){
        if (i % 60 == 0 && i / 60 > 1)
            cout << "\r\033[2KTime remaining: " << i / 60 << " minutes" << flush;
        if (i % 60 == 0 && i / 60 == 1)
            cout << "\r\033[2KTime remaining: " << i / 60 << " minute" << flush;
        if (i / 60 == 0 && i % 60 <= 30 && i % 60 != 1)
            cout << "\r\033[2KTime remaining: " << i % 60 << " seconds" << flush;
        if (i / 60 == 0 && i % 60 == 1)
            cout << "\r\033[2KTime remaining: " << i % 60 << " second" << flush;
        sleep(1);
    }

    string title = "Take a Break!";
    string message = "Work session complete!";

    cout << "\r\033[2K" << message << flush;
    cout << "\n" << title << endl;
    notifyUser(title, message); // Notify the user that the work session is complete

    return 0;
}