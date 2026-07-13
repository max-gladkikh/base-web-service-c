#include <fcgi_stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    // Цикл обработки входящих FastCGI запросов
    while (FCGI_Accept() >= 0) {
        // Вывод HTTP-заголовков
        printf("Content-type: text/plain\r\n\r\n");
        
        char full_res[256];

        char *query_string = getenv("QUERY_STRING");
        if (query_string && strlen(query_string) > 0) {
            // Примечание: парсить строку на пары ключ=значение нужно вручную
        }

        char *header_id = getenv("HTTP_HEADERID");

        char post_data_res[256];
        char *content_length_str = getenv("CONTENT_LENGTH");
        int content_length = content_length_str ? atoi(content_length_str) : 0;
        if (content_length > 0) {
            // Выделяем буфер под размер POST-данных (+1 для терминирующего нуля)
            char *post_data = malloc(content_length + 1);
            if (post_data != NULL) {
                // Читаем данные из stdin (fcgi_stdio подменяет его на поток от Nginx)
                fread(post_data, 1, content_length, stdin);
                post_data[content_length] = '\0'; // Закрываем строку

                // Примечание: парсить строку на пары ключ=значение нужно вручную
                int written = snprintf(post_data_res, sizeof(post_data_res),
                    "PostVars=%s", post_data);

                free(post_data); // Освобождаем память
            }
        }

        int written = snprintf(full_res, sizeof(full_res),
            "Hello from C web service! HeaderId=%s GetVars=%s %s",
            header_id, query_string, post_data_res);

        // Вывод тела ответа
        printf(full_res);
    }
    return 0;
}