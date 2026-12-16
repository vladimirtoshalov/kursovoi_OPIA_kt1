#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

//ВАРИАНТ 26, КТ1
//Автор: Тощалов Владимир, группа бОТИ-261

//число отсчётов
#define N 5
//значение пропуска измерения
#define NO_DATA (-1.0f)

//состояния компонента
enum State {
    STATE_NORM = 0,
    STATE_RISE = 1,
    STATE_FALL = 2
};

//момент и тип инцидента (заготовка для КТ2)
typedef struct {
    int time;
    int type;
} Incident;

//чтение одного значения компонента из файла, 1 - успех, 0 - ошибка
int read_component_value(FILE* file, float* x);

//расчет показателя Q при k = 2, x_prev - значение X[i-2]
float calc_q(float x_cur, float x_prev);

//проверка состояния по изменению Q, 0 - Норма, 1 - Рост, 2 - Снижение
int check_state(float q_cur, float q_prev);

//проверка инцидента по состояниям компонентов, 1 - есть, 0 - нет
int check_incident(int s_srv, int s_ram, int s_tmp);

//вывод результатов одного отсчёта (SRV, RAM, TMP и инцидент)
void print_result(int t, float srv_q, float ram_q, float tmp_q,
    int srv_state, int ram_state, int tmp_state, int incident);

int main() {

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    //окна значений и показателей (NO_DATA - нет данных)
    float srv_x2 = NO_DATA, srv_x1 = NO_DATA, srv_q_prev = NO_DATA;
    float ram_x2 = NO_DATA, ram_x1 = NO_DATA, ram_q_prev = NO_DATA;
    float tmp_x2 = NO_DATA, tmp_x1 = NO_DATA, tmp_q_prev = NO_DATA;
    float srv_x, ram_x, tmp_x, srv_q, ram_q, tmp_q;
    int t, srv_state, ram_state, tmp_state, incident;
    FILE* file;

    printf("Программа контроля облачной инфраструктуры (вариант 26)\n");
    printf("Программа читает измерения SRV, RAM, TMP из файла telemetry.txt,\n");
    printf("считает показатель Q и определяет состояние компонентов\n");

    file = fopen("telemetry.txt", "r");
    if (file == NULL) {
        printf("Ошибка открытия файла telemetry.txt\n");
        return 1;
    }

    //блок чтения, расчета и вывода по отсчётам
    for (t = 1; t <= N; t++) {

        if (read_component_value(file, &srv_x) == 0 ||
            read_component_value(file, &ram_x) == 0 ||
            read_component_value(file, &tmp_x) == 0) {
            printf("Ошибка чтения файла telemetry.txt\n");
            fclose(file);
            return 1;
        }

        //расчет показателей Q и проверка состояний
        srv_q = calc_q(srv_x, srv_x2);
        ram_q = calc_q(ram_x, ram_x2);
        tmp_q = calc_q(tmp_x, tmp_x2);

        srv_state = check_state(srv_q, srv_q_prev);
        ram_state = check_state(ram_q, ram_q_prev);
        tmp_state = check_state(tmp_q, tmp_q_prev);

        incident = check_incident(srv_state, ram_state, tmp_state);

        //вывод результатов отсчёта
        print_result(t, srv_q, ram_q, tmp_q,
            srv_state, ram_state, tmp_state, incident);

        srv_x2 = srv_x1; srv_x1 = srv_x; srv_q_prev = srv_q;
        ram_x2 = ram_x1; ram_x1 = ram_x; ram_q_prev = ram_q;
        tmp_x2 = tmp_x1; tmp_x1 = tmp_x; tmp_q_prev = tmp_q;
    }

    fclose(file);
    return 0;
}

int read_component_value(FILE* file, float* x) {
    if (fscanf(file, "%f", x) != 1)
        return 0;
    return 1;
}

float calc_q(float x_cur, float x_prev) {
    float rel;

    if (x_cur == NO_DATA || x_prev == NO_DATA || x_prev == 0.0f)
        return NO_DATA;

    rel = (x_cur - x_prev) / x_prev;
    return rel * rel;
}

int check_state(float q_cur, float q_prev) {

    if (q_cur == NO_DATA || q_prev == NO_DATA)
        return STATE_NORM;
    if (q_cur > q_prev)
        return STATE_RISE;
    if (q_cur < q_prev)
        return STATE_FALL;
    return STATE_NORM;
}

int check_incident(int s_srv, int s_ram, int s_tmp) {
    //противоположные тенденции (STATE_RISE и STATE_FALL) у пары разных компонентов (заготовка под КТ2)
    if (s_srv == STATE_RISE && (s_ram == STATE_FALL || s_tmp == STATE_FALL))
        return 1;
    if (s_ram == STATE_RISE && (s_srv == STATE_FALL || s_tmp == STATE_FALL))
        return 1;
    if (s_tmp == STATE_RISE && (s_srv == STATE_FALL || s_ram == STATE_FALL))
        return 1;
    return 0;
}

void print_result(int t, float srv_q, float ram_q, float tmp_q,
    int srv_state, int ram_state, int tmp_state, int incident) {
    const char* state_names[3] = { "Норма", "Рост", "Снижение" };

    printf("\nt = %d\n", t);
    printf("SRV: Q = ");
    if (srv_q == NO_DATA) printf("н/д");
    else printf("%.6f", srv_q);
    printf(" Состояние = %s\n", state_names[srv_state]);

    printf("RAM: Q = ");
    if (ram_q == NO_DATA) printf("н/д");
    else printf("%.6f", ram_q);
    printf(" Состояние = %s\n", state_names[ram_state]);

    printf("TMP: Q = ");
    if (tmp_q == NO_DATA) printf("н/д");
    else printf("%.6f", tmp_q);
    printf(" Состояние = %s\n", state_names[tmp_state]);

    printf("Инцидент = %s\n", incident ? "да" : "нет");
}
