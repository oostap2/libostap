#include "stdio.h"
#include "libostap.h"
#include "time.h"
#include "stdlib.h"
#include "ctype.h"

typedef struct {
    int x;
} ExceptionObject;

void forceException(void) {
    volatile ExceptionObject* object = NULL;
    object->x = 0;
}

void say(const char message[]) {
    if (message == NULL) return;
    printf("%s\n", message);
}

void timeSay(const char message[]) {
    if (message == NULL) return;
    long long total_millis = (long long)clock() * 1000 / CLOCKS_PER_SEC;

    char hours   = (total_millis / 3600000) % 24;
    char minutes = (total_millis / 60000) % 60;
    char seconds = (total_millis / 1000) % 60;
    short millis = total_millis % 1000;

    printf("%02d:%02d:%02d:%03d: ", hours, minutes, seconds, millis);
    say(message);
}

const char* getCompactValueString(long long srcValue) {
    static char buffer[32];
    const char* prefix = "";

    if (srcValue < 0) {
        prefix = "-";
        srcValue = -srcValue;
    }

    if (srcValue < 1000) {
        snprintf(buffer, sizeof(buffer), "%s%lld", prefix, srcValue);
    } else if (srcValue < 10000) {
        snprintf(buffer, sizeof(buffer), "%s%lld.%lldk", prefix, srcValue / 1000, (srcValue % 1000) / 100);
    } else if (srcValue < 1000000) {
        snprintf(buffer, sizeof(buffer), "%s%lldk", prefix, srcValue / 1000);
    } else if (srcValue < 10000000) {
        snprintf(buffer, sizeof(buffer), "%s%lld.%lldm", prefix, srcValue / 1000000, (srcValue % 1000000) / 100000);
    } else {
        snprintf(buffer, sizeof(buffer), "%s%lldm", prefix, srcValue / 1000000);
    }

    return buffer;
}

const char* getLoremIpsum(void) {
    return "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Quisque eu eros eu ligula tempor mattis. Donec suscipit ante a ex placerat ullamcorper. Praesent vel mattis eros, vel volutpat ante # #Ut urna magna, gravida in aliquet a, mattis a justo. Proin sodales lectus enim, vel cursus mi fringilla nec. Cras rutrum feugiat nibh, a ornare quam venenatis blandit. Nunc massa ante, scelerisque vel ligula quis, consequat porttitor ex. Maecenas et ante nibh. Pellentesque habitant morbi tristique senectus et netus et malesuada fames ac turpis egestas. Praesent mollis mattis magna, vel feugiat purus scelerisque non. Donec neque lorem, dignissim et commodo sed, vestibulum quis enim";
}

const char* generateRandomName(void) {
    static char buffer[64];
    static int seeded = 0;

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    const char* masks[] = {
        "cvcv", "vcvc", "cvccv", "cvcvc", "vccv", "cvc'vc", "cvcvn"
    };
    const char* consonants[] = {
        "b", "c", "d", "f", "g", "h", "k", "l", "m", "n",
        "p", "r", "s", "t", "v", "z", "sh", "tr", "kr", "dr"
    };
    const char* vowels[] = {
        "a", "e", "i", "o", "u", "y", "ae", "ia"
    };

    int masksCount = sizeof(masks) / sizeof(masks[0]);
    int consCount = sizeof(consonants) / sizeof(consonants[0]);
    int vowelsCount = sizeof(vowels) / sizeof(vowels[0]);

    const char* mask = masks[rand() % masksCount];
    size_t pos = 0;

    for (int i = 0; mask[i] != '\0'; i++) {
        const char* part = NULL;

        if (mask[i] == 'c') {
            part = consonants[rand() % consCount];
        } else if (mask[i] == 'v') {
            part = vowels[rand() % vowelsCount];
        } else {
            if (pos < sizeof(buffer) - 1) {
                buffer[pos++] = mask[i];
            }
            continue;
        }

        for (int j = 0; part[j] != '\0' && pos < sizeof(buffer) - 1; j++) {
            buffer[pos++] = part[j];
        }
    }

    buffer[pos] = '\0';

    if (pos > 0) {
        buffer[0] = (char)toupper((unsigned char)buffer[0]);
    }

    return buffer;
}

const char* toRoman(int number) {
    static char buffer[32];
    if (number <= 0 || number > 3999) {
        snprintf(buffer, sizeof(buffer), "%d", number);
        return buffer;
    }

    const int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    const char* numerals[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

    int pos = 0;
    for (int i = 0; i < 13; i++) {
        while (number >= values[i]) {
            const char* sym = numerals[i];
            for (int j = 0; sym[j] != '\0'; j++) {
                buffer[pos++] = sym[j];
            }
            number -= values[i];
        }
    }
    buffer[pos] = '\0';
    return buffer;
}

double clamp(double value, double min, double max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

double lerp(double a, double b, double t) {
    return a + t * (b - a);
}

unsigned long hash(const char str[]) {
    unsigned long hash = 5381;
    if (str == NULL) return 0;

    for (int i = 0; str[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)str[i];
    }
    return hash;
}
