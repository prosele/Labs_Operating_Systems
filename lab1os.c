#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>

#define MAX_USERS 100

int count = 0;
char terminals[MAX_USERS][32];
int term_count = 0;
// Обработчик прерывания
void func() {
    count += 1;
    if (count == 5) {
        // Выводим заголовок через write
        const char *header = "\nИмена терминалов, на которые посылалась почта:\n";
        write(STDOUT_FILENO, header, strlen(header));
        
        // Выводим терминалы через write
        for (int i = 0; i < term_count; i++) {
            write(STDOUT_FILENO, terminals[i], strlen(terminals[i]));
        }
        _exit(0);
    }
}

int main()
{
    int p1[2], p2[2]; // Объявляем каналы для связи между процессами
    struct sigaction arg;
    arg.sa_handler = func;
    sigprocmask(0, 0, &arg.sa_mask);
    arg.sa_flags = 0; // При каждом появлении сигнала будет использоваться sa_handler
    sigaction(SIGINT, &arg, 0);
    
    
        // who | awk"{print $1, $2}"
        pipe(p1);
        pipe(p2);
        if (fork()==0) // Создание дочернего процесса
        {
            close(p2[0]);
            close(p2[1]);
            close(p1[0]);
            dup2(p1[1],1);
            close(p1[1]);
            execl("/usr/bin/who", "who", NULL);
            _exit(1);
        }
        else
        {
            wait(0); // Ожидание завершения дочернего процесса
        }        
        if (fork()==0)
        {
            close(p1[1]);
            close(p2[0]);
            dup2(p1[0],0);
            close(p1[0]);
            dup2(p2[1],1);
            close(p2[1]);
            execl("/usr/bin/awk", "awk", "{print $1, $2}", NULL);
            _exit(1); 
        }
        else
        {
            close(p1[0]);
            close(p1[1]);
            close(p2[1]);
            wait(0);

            FILE * fp = fdopen(p2[0], "r"); // Преобразуем файловый дескриптор в FILE* (буферизованный поток)
            // line будет указывать на буфер для строки, NULL говорит getline() самой выделить память
            char * line = NULL;

            /* Переменная для хранения размера выделенного буфера 
            getline() обновляет это значение при перераспределении памяти
            Начинаем с 0, так как буфер еще не выделен */
            size_t len = 0;
            ssize_t read; 

            // Проверка ошибок
            if (!fp) {
                perror("fdopen");
                exit(1); // Завершить программу с ошибкой
            }

            while ((read = getline(&line, &len, fp)) != -1) {
            char *first = line; // first теперь указывает на начало строки - имя пользователя
            char *second = strchr(line, ' '); // strchr ищет первый пробел в строке
            if (second != NULL) {
                *second = '\0'; // Заменяем пробел на нулевой символ (\0)             
                second += 1; // Сдвигаем указатель second на 1 символ вперед - на начало второго слова                     
            }
            // Добавление уникальных терминалов
            if (second && term_count < MAX_USERS) {
                int found = 0; // Флаг, который показывает, найден ли уже такой терминал в массиве с терминалами

                // Проверка на дубликаты
                for (int i = 0; i < term_count; i++) {
                // strcmp сравнивает строки: возвращает 0 если они идентичны
                    if (strcmp(terminals[i], second) == 0) {
                    found = 1;
                    break;
                    }
                }
                if (!found) {
                /* Копирует максимум 31 символ из second в массив
                Если second длиннее 31 символа - обрезает до 31
                Если second короче 31 - добавляет \0 в конце*/
                    strncpy(terminals[term_count], second, 31);
                    terminals[term_count][31] = '\0';
                    term_count += 1;
                }
            }
            // echo "Test" | mail -s "Test" username
            if (fork() == 0) {
                int mail_pipe[2];
                pipe(mail_pipe);

                if (fork() == 0) {
                    close(mail_pipe[1]);
                    dup2(mail_pipe[0], 0);
                    close(mail_pipe[0]);
                    execl("/usr/bin/mail", "mail", "-s", "Test", first, NULL);
                    _exit(1);
                } else {
                    close(mail_pipe[0]);
                    const char *body = "Test\n"; // Указатель на строковую константу "Test\n"
                    write(mail_pipe[1], body, strlen(body));
                    close(mail_pipe[1]);
                    wait(0);
                    _exit(0);
                }
            } else {
                  wait(0);
              }
            }
            if (line)
                free(line); // Освобождаем последний буфер
            close(fp);
        
        sleep(1);
        sleep(1);
        sleep(1);
        sleep(1);
        sleep(1);
        sleep(1);
        sleep(1);
        
    }
    return 0;
}

