/* Автор: Плахута А.А. , бТИИ-262 */

/*
 * Главный модуль программы моделирования маршрутизатора:
 * print_greeting - выводит приветствие и назначение программы на русском языке
 * strip_newline - удаляет символ перевода строки в конце введённой строки
 * is_exit_command - проверяет, ввёл ли пользователь команду завершения работы
 * print_summary - выводит итоговую статистику по полученным, дубликатам и архиву
 * main - управляет циклом приёма и обработки сообщений маршрутизатора
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "event.h"
#include "buffer.h"

#define LINE_BUF_MAX 128

static void print_greeting(void);
static void strip_newline(char *pline);
static int is_exit_command(const char *pline);
static void print_summary(const RouterBuffer *pbuf);

/*
 * Выводит приветствие пользователя и краткое описание назначения программы.
 */
static void print_greeting(void)
{
	printf("Здравствуйте! Это программа моделирования работы маршрутизатора.\n");
	printf("Назначение: приём сообщений вида 'час:минута node packets drops', фильтрация\n");
	printf("дубликатов за 10 минут и архивация записей при заполнении буфера на 96%%.\n");
	printf("Для завершения ввода введите пустую строку или 'exit'.\n\n");
}

/*
 * Удаляет завершающие символы '\n' и '\r' из строки.
 * pline - указатель на строку
 */
static void strip_newline(char *pline)
{
	size_t len;

	if (pline == NULL) {
		return;
	}

	len = strlen(pline);

	while (len > 0 && (pline[len - 1] == '\n' || pline[len - 1] == '\r')) {
		pline[len - 1] = '\0';
		len--;
	}
}

/*
 * Проверяет, является ли строка командой выхода из программы.
 * pline - указатель на строку
 * возвращает 1 при выходе, иначе 0
 */
static int is_exit_command(const char *pline)
{
	if (pline == NULL) {
		return 1;
	}

	if (pline[0] == '\0') {
		return 1;
	}

	if (strcmp(pline, "exit") == 0) {
		return 1;
	}

	return 0;
}

/*
 * Выводит итоговую статистику по записям маршрутизатора.
 * pbuf - указатель на буфер с накопленными счётчиками
 */
static void print_summary(const RouterBuffer *pbuf)
{
	if (pbuf == NULL) {
		return;
	}

	printf("\nИтоговая статистика:\n");
	printf("Получено записей: %d\n", buffer_get_received(pbuf));
	printf("Отброшено как дубликаты: %d\n", buffer_get_duplicates(pbuf));
	printf("Записано в архив: %d\n", buffer_get_archived(pbuf));
}

/*
 * Точка входа: настраивает кодировку, читает сообщения и выводит статистику.
 * возвращает 0 при успешном завершении
 */
int main(void)
{
	char line[LINE_BUF_MAX];
	Event ev;
	RouterBuffer buf;

	system("chcp 65001 > nul");
	buffer_init(&buf);
	print_greeting();

	while (fgets(line, sizeof(line), stdin) != NULL) {
		strip_newline(line);

		if (is_exit_command(line)) {
			break;
		}

		if (event_parse(line, &ev)) {
			buffer_process(&buf, &ev);
		} else {
			printf("Некорректный формат сообщения. Ожидается: час:минута node packets drops\n");
		}
	}

	/* Если в буфере остались неархивированные записи после завершения ввода, переносим их в архив */
	buffer_flush(&buf);
	print_summary(&buf);

	return 0;
}