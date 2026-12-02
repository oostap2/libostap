#pragma once


void forceException(void);

void say(const char message[]);

void timeSay(const char message[]);

const char* getCompactValueString(long long srcValue);

const char* getLoremIpsum(void);

const char* generateRandomName(void);

const char* toRoman(int number);

double clamp(double value, double min, double max);

double lerp(double a, double b, double t);

unsigned long hash(const char str[]);
