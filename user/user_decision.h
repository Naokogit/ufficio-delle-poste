#ifndef USER_DECISION_H
#define USER_DECISION_H

#include <stdlib.h>
#include "../config/config.h"

float get_random_probability(float min, float max);
int decision_maker(int day, float *p_serv, float p_min, float p_max, float delta);
int should_user_go_to_poste(int day, float* p_serv, float delta, const Config* config);

#endif // USER_DECISION_H