#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include "cJSON.h"

struct memory
{
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, struct memory *clientp)
{
  size_t realsize = size * nmemb;
  struct memory *mem = clientp;

  char *ptr = realloc(mem->response, mem->size + realsize + 1);
  if (!ptr)
    return 0; /* out of memory */

  mem->response = ptr;
  memcpy(&(mem->response[mem->size]), data, realsize);
  mem->size += realsize;
  mem->response[mem->size] = 0;

  return realsize;
}

int main(void)
{
  unsigned int offset = 0;

  char api_url_offset[150];

  char offset_str[20];

  char api_url_token[100];

  CURLcode res;

  while (1)
  {
    struct memory chunk = {0};

    CURL *curl = curl_easy_init();
    FILE *archivo_token = fopen("token", "r");
    FILE *registro = fopen("registro.txt", "a");

    if (archivo_token == NULL || registro == NULL)
    {
      printf("Error al abrir archivos\n");
      return -1;
    }

    if (fgets(api_url_token, sizeof(api_url_token), archivo_token) != NULL)
    {
      api_url_token[strcspn(api_url_token, "\n")] = '\0';
    }

    if (curl)
    {

      snprintf(offset_str, sizeof(offset_str), "%u", offset);

      strcpy(api_url_offset, api_url_token);
      strcat(api_url_offset, "getUpdates?offset=");
      strcat(api_url_offset, offset_str);

      curl_easy_setopt(curl, CURLOPT_URL, api_url_offset);
      curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
      curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

      res = curl_easy_perform(curl);
      if (res != 0)
      {
        printf("Error codigo: %d\n", res);
        printf("Error: %s\n", curl_easy_strerror(res));
        return EXIT_FAILURE;
      }

      printf("%s\n", chunk.response);
    }

    cJSON *json = cJSON_Parse(chunk.response);

    cJSON *result_json = NULL;
    cJSON *result_item_json = NULL;
    cJSON *update_id = NULL;
    cJSON *message_json = NULL;
    cJSON *chat_json = NULL;
    cJSON *chat_id_json = NULL;
    cJSON *chat_text_json = NULL;
    cJSON *first_name_json = NULL;
    cJSON *date_json = NULL;

    result_json = cJSON_GetObjectItemCaseSensitive(json, "result");

    cJSON_ArrayForEach(result_item_json, result_json)
    {
      update_id = cJSON_GetObjectItemCaseSensitive(result_item_json, "update_id");
      message_json = cJSON_GetObjectItemCaseSensitive(result_item_json, "message");
      chat_json = cJSON_GetObjectItemCaseSensitive(message_json, "chat");
      chat_text_json = cJSON_GetObjectItemCaseSensitive(message_json, "text");
      chat_id_json = cJSON_GetObjectItemCaseSensitive(chat_json, "id");
      first_name_json = cJSON_GetObjectItemCaseSensitive(chat_json, "first_name");
      date_json = cJSON_GetObjectItemCaseSensitive(message_json, "date");

      if (cJSON_IsString(chat_text_json))
      {
        unsigned long int chat_id = (unsigned long int)chat_id_json->valuedouble;

        fprintf(registro, "--Recibido-- Date: %lu | Chat ID: %lu | Usuario: %s | Mensaje: %s\n",
                (long unsigned int)date_json->valuedouble,
                (long unsigned int)chat_id_json->valuedouble,
                first_name_json->valuestring,
                chat_text_json->valuestring);

        if (strcmp(chat_text_json->valuestring, "transformate") == 0 || strcmp(chat_text_json->valuestring, "Transformate") == 0)
        {
          char api_url_send[250];
          char api_url_chat_id[50];

          strcpy(api_url_send, api_url_token);
          snprintf(api_url_chat_id, sizeof(api_url_send),
                   "sendAnimation?chat_id=%lu",
                   chat_id);
          strcat(api_url_send, api_url_chat_id);
          strcat(api_url_send, "&animation=CgACAgQAAxkBAAOdawRrOGLcUhbsDFHM8kPerZEHOTIAAjMEAALShpVRZeqxXqYngMk9BA");

          // printf("%s\n", api_url_send);
          curl_easy_setopt(curl, CURLOPT_URL, api_url_send);

          fprintf(registro, "--Enviado-- Date: %lu | Chat ID: %lu | Usuario: %s | Mensaje: %s\n",
                  (long unsigned int)date_json->valuedouble,
                  (long unsigned int)chat_id_json->valuedouble,
                  first_name_json->valuestring,
                  "GIF = CgACAgQAAxkBAAOdawRrOGLcUhbsDFHM8kPerZEHOTIAAjMEAALShpVRZeqxXqYngMk9BA");
        }

        if ((strcmp(chat_text_json->valuestring, "Hola") == 0) || (strcmp(chat_text_json->valuestring, "hola") == 0))
        {
          char api_url_send[250];
          char api_url_chat_id[50];
          char saludo[40] = "Hola ";

          strcpy(api_url_send, api_url_token);
          snprintf(api_url_chat_id, sizeof(api_url_send),
                   "sendMessage?chat_id=%lu",
                   chat_id);
          strcat(api_url_send, api_url_chat_id);
          strcat(api_url_send, "&text=Hola%20");
          strcat(api_url_send, first_name_json->valuestring);

          // printf("%s\n", api_url_send);
          curl_easy_setopt(curl, CURLOPT_URL, api_url_send);

          strcat(saludo, first_name_json->valuestring);

          fprintf(registro, "--Enviado-- Date: %lu | Chat ID: %lu | Usuario: %s | Mensaje: %s\n",
                  (long unsigned int)date_json->valuedouble,
                  (long unsigned int)chat_id_json->valuedouble,
                  first_name_json->valuestring,
                  saludo);
        }

        if ((strcmp(chat_text_json->valuestring, "Chau") == 0) || (strcmp(chat_text_json->valuestring, "chau") == 0))
        {
          char api_url_send[250];
          char api_url_chat_id[50];
          char saludo[40] = "Nos vemos ";

          strcpy(api_url_send, api_url_token);
          snprintf(api_url_chat_id, sizeof(api_url_send),
                   "sendMessage?chat_id=%lu",
                   chat_id);
          strcat(api_url_send, api_url_chat_id);
          strcat(api_url_send, "&text=Nos%20vemos%20");
          strcat(api_url_send, first_name_json->valuestring);

          // printf("%s\n", api_url_send);
          curl_easy_setopt(curl, CURLOPT_URL, api_url_send);

          strcat(saludo, first_name_json->valuestring);

          fprintf(registro, "--Enviado-- Date: %lu | Chat ID: %lu | Usuario: %s | Mensaje: %s\n",
                  (long unsigned int)date_json->valuedouble,
                  (long unsigned int)chat_id_json->valuedouble,
                  first_name_json->valuestring,
                  saludo);
        }

        res = curl_easy_perform(curl);
        if (res != 0)
        {
          printf("Error codigo: %d\n", res);
          printf("Error: %s\n", curl_easy_strerror(res));
          return EXIT_FAILURE;
        }

        fflush(registro);
      }

      if (chat_text_json)
      {
        if (update_id != NULL)
        {
          offset = update_id->valueint;
          ++offset;
        }
      }
    }
    free(chunk.response);

    fclose(archivo_token);
    fclose(registro);
    curl_easy_cleanup(curl);
    sleep(2);
  }
}