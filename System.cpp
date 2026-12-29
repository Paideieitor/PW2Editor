#include <cstdarg>
#include <iostream>
#include <chrono>
#ifndef _WIN32
#include <unistd.h>
#endif

#include "System.h"

#include "Utils/FileUtils.h"

const char* logLevels[] = {
	"NONE",
	"CRITICAL",
	"WARNING",
	"INFO",
	"DEBUG",
};

string logStr = string();

#define TEMP_LOGS 1

string GetLogName()
{
	if (logStr.empty())
	{
		time_t currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		logStr = GetAbsolutePath("Logs");
        logStr += PATH_SEPARATOR;
#if TEMP_LOGS
        logStr += "temp.log";
        FILE* file = fopen(logStr.c_str(), "w");
        if (file)
            fclose(file);
#else
        logStr += to_string(currentTime) + ".log";
#endif
	}
	return logStr;
}

void Log(LogLevel logLevel, const char* format, ...)
{
	if (logLevel > MAX_LOG_LEVEL)
		return;
	
	string logName = GetLogName();
    FILE* logFile = fopen(logName.c_str(), "a");
    if (logFile == nullptr)
        printf("ERROR logging\n");
    fseek(logFile, 0, SEEK_END);

    fprintf(logFile, "%s: ", logLevels[logLevel]);

    va_list args;
    va_start(args, format);
    vfprintf(logFile, format, args);
    va_end(args);

    fprintf(logFile, "\n");
    fclose(logFile);
// #ifndef _WIN32
//     fflush(stdout);
//     int stdoutBackup = dup(STDOUT_FILENO);
// #endif
// 	FILE* logFile = freopen(logName.c_str(), "a", stdout);
// 	if (logFile == nullptr)
// 	{
// 		return;
// 	}
// 	fseek(logFile, 0, SEEK_END);
// 
// 	printf("%s: ", logLevels[logLevel]);
// 
// 	va_list args;
// 	va_start(args, format);
// 	vprintf(format, args);
// 	va_end(args);
// 
// 	printf("\n");
// 
// 	fclose(logFile);
// 
// #ifndef _WIN32
//     fflush(stdout);
//     dup2(stdoutBackup, STDOUT_FILENO);
//     close(stdoutBackup);
// #endif
}
