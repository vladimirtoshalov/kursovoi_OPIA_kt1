#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

//ВАРИАНТ 26, КТ1
//Автор: Тощалов Владимир, группа бОТИ-261

//число отсчётов
#define N 5
//нет данных
#define NO_DATA (-1.0f)
//состояния компонента
#define NORM 0
#define RISE 1
#define FALL 2

//момент и тип инцидента (заготовка для КТ2)
typedef struct {
    int time;
    int type;
} Incident;

//чтение значения компонента из файла
int input_value(FILE* file, float* x);

//расчет показателя Q по формуле варианта, x_prev - значение X[i-k] при k = 2
//н/д = NO_DATA (пропуск)
float calc_q(float x_cur, float x_prev);

//проверка состояния по изменению Q, NORM - Норма, RISE - Рост, FALL - Снижение
int check_state(float q_cur, float q_prev);

//вывод результатов отсчёта (SRV, RAM, TMP и инцидент)
void print_result(int t, float srv_q, float ram_q, float tmp_q,
    int srv_state, int ram_state, int tmp_state, int incident);

//проверка инцидента по состояниям компонентов, 1 - есть, 0 - нет
//инцидент - противоположные тенденции у пары разных компонентов (заготовка для КТ2)
int check_incident(int s_srv, int s_ram, int s_tmp);

int main() {

    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    //окна значений и показателей (NO_DATA - нет данных):
    float srv_x2 = NO_DATA, srv_x1 = NO_DATA, srv_q_prev = NO_DATA;
    float ram_x2 = NO_DATA, ram_x1 = NO_DATA, ram_q_prev = NO_DATA;
    float tmp_x2 = NO_DATA, tmp_x1 = NO_DATA, tmp_q_prev = NO_DATA;
    float srv_x, ram_x, tmp_x, srv_q, ram_q, tmp_q;
    int t, srv_state, ram_state, tmp_state, incident;
    FILE* file;

    printf("Программа контроля облачной инфраструктуры (вариант 26)\n");
    printf("Данные читаются из файла telemetry.txt, пропуск измерения: -1.0\n");

    file = fopen("telemetry.txt", "r");
    if (file == NULL) {
        printf("Ошибка открытия файла telemetry.txt\n");
        return 1;
    }

    printf("\n");

    //блок чтения, расчета и вывода по отсчётам
    for (t = 1; t <= N; t++) {

        if (input_value(file, &srv_x) == 0) {
            printf("Ошибка чтения файла telemetry.txt\n");
            fclose(file);
            return 1;
        }
        if (input_value(file, &ram_x) == 0) {
            printf("Ошибка чтения файла telemetry.txt\n");
            fclose(file);
            return 1;
        }
        if (input_value(file, &tmp_x) == 0) {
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

int input_value(FILE* file, float* x) {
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
        return NORM;
    if (q_cur > q_prev)
        return RISE;
    if (q_cur < q_prev)
        return FALL;
    return NORM;
}

void print_result(int t, float srv_q, float ram_q, float tmp_q,
    int srv_state, int ram_state, int tmp_state, int incident) {
    const char* st[3] = { "Норма", "Рост", "Снижение" };

    printf("\nt = %d\n", t);

    printf("SRV: Q = ");
    if (srv_q == NO_DATA) printf("н/д");
    else printf("%.6f", srv_q);
    printf(" Состояние = %s\n", st[srv_state]);

    printf("RAM: Q = ");
    if (ram_q == NO_DATA) printf("н/д");
    else printf("%.6f", ram_q);
    printf(" Состояние = %s\n", st[ram_state]);

    printf("TMP: Q = ");
    if (tmp_q == NO_DATA) printf("н/д");
    else printf("%.6f", tmp_q);
    printf(" Состояние = %s\n", st[tmp_state]);

    printf("Инцидент = %s\n", incident ? "да" : "нет");
}

int check_incident(int s_srv, int s_ram, int s_tmp) {
    //противоположные тенденции (RISE и FALL) пары разных компонентов (заготовка под КТ2)
    if (s_srv == RISE && (s_ram == FALL || s_tmp == FALL))
        return 1;
    if (s_ram == RISE && (s_srv == FALL || s_tmp == FALL))
        return 1;
    if (s_tmp == RISE && (s_srv == FALL || s_ram == FALL))
        return 1;
    return 0;
}
