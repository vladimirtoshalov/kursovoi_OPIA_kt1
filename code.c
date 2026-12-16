#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

//ВАРИАНТ 26, КТ1
//Автор: Тощалов Владимир, группа бОТИ-261

//число отсчётов
#define N 5

//момент и тип инцидента (заготовка для КТ2)
typedef struct {
    int time;
    int type;
} Incident;

//чтение значения компонента из файла
int read_value(FILE* file, float* x);

//расчет показателя Q по формуле варианта, x_prev - значение X[i-k] при k = 2
//н/д = -1.0 (пропуск)
float calc_q(float x_cur, float x_prev);

//проверка состояния по изменению Q, 0 - Норма, 1 - Рост, 2 - Снижение
int check_state(float q_cur, float q_prev);

//вывод строки результата: компонент, показатель Q, состояние
void print_result(char* comp_name, float q, int state);

//проверка инцидента по состояниям компонентов, 1 - есть, 0 - нет
//инцидент - противоположные тенденции у пары разных компонентов (заготовка для КТ2)
int check_incident(int s_srv, int s_ram, int s_tmp);

int main() {

    setlocale(LC_CTYPE, "Russian");

    //окна значений и показателей (-1.0 - нет данных):
    float srv_x2 = -1.0, srv_x1 = -1.0, srv_q_prev = -1.0;
    float ram_x2 = -1.0, ram_x1 = -1.0, ram_q_prev = -1.0;
    float tmp_x2 = -1.0, tmp_x1 = -1.0, tmp_q_prev = -1.0;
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

        if (read_value(file, &srv_x) == 0) {
            printf("Ошибка чтения файла telemetry.txt\n");
            fclose(file);
            return 1;
        }
        if (read_value(file, &ram_x) == 0) {
            printf("Ошибка чтения файла telemetry.txt\n");
            fclose(file);
            return 1;
        }
        if (read_value(file, &tmp_x) == 0) {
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

        //вывод результатов отсчёта
        printf("\nt = %d\n", t);
        print_result("SRV", srv_q, srv_state);
        print_result("RAM", ram_q, ram_state);
        print_result("TMP", tmp_q, tmp_state);

        incident = check_incident(srv_state, ram_state, tmp_state);
        printf("Инцидент = %s\n", incident ? "да" : "нет");

        srv_x2 = srv_x1; srv_x1 = srv_x; srv_q_prev = srv_q;
        ram_x2 = ram_x1; ram_x1 = ram_x; ram_q_prev = ram_q;
        tmp_x2 = tmp_x1; tmp_x1 = tmp_x; tmp_q_prev = tmp_q;
    }

    fclose(file);
    return 0;
}

int read_value(FILE* file, float* x) {
    if (fscanf(file, "%f", x) != 1)
        return 0;
    return 1;
}

float calc_q(float x_cur, float x_prev) {
    float rel;

    if (x_cur == -1.0 || x_prev == -1.0 || x_prev == 0.0)
        return -1.0;

    rel = (x_cur - x_prev) / x_prev;
    return rel * rel;
}

int check_state(float q_cur, float q_prev) {

    if (q_cur == -1.0 || q_prev == -1.0)
        return 0;
    if (q_cur > q_prev)
        return 1;
    if (q_cur < q_prev)
        return 2;
    return 0;
}

void print_result(char* comp_name, float q, int state) {
    printf("%s: Q = ", comp_name);
    if (q == -1.0)
        printf("н/д");
    else
        printf("%.6f", q);
    if (state == 1)
        printf(" Состояние = Рост\n");
    else if (state == 2)
        printf(" Состояние = Снижение\n");
    else
        printf(" Состояние = Норма\n");
}

int check_incident(int s_srv, int s_ram, int s_tmp) {
    //противоположные тенденции (1 - Рост, 2 - Снижение) пары разных компонентов(Заготовка под КТ2)
    if (s_srv == 1 && (s_ram == 2 || s_tmp == 2))
        return 1;
    if (s_ram == 1 && (s_srv == 2 || s_tmp == 2))
        return 1;
    if (s_tmp == 1 && (s_srv == 2 || s_ram == 2))
        return 1;
    return 0;
}
