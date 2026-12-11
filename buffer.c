/* Автор: Плахута А.А. , бТИИ-262 */

/*
 * Реализация буферизации событий маршрутизатора и архивации при пороге 96%:
 * buffer_threshold - вычисляет порог заполнения буфера для архивации в записях
 * buffer_append_archive - дописывает запись в файл архива
 * buffer_init - обнуляет счётчики и состояние буфера
 * buffer_process - учитывает запись, отсекает дубликаты и запускает архивацию
 * buffer_flush - архивирует накопленные записи и очищает буфер
 * buffer_get_received - возвращает число полученных записей
 * buffer_get_duplicates - возвращает число отброшенных дубликатов
 * buffer_get_archived - возвращает число заархивированных записей
 */

#include <stdio.h>

#include "buffer.h"

#define ARCHIVE_FILE_NAME "router_archive.txt"

static int buffer_threshold(void);
static int buffer_append_archive(const Event *pevent);

/*
 * Вычисляет минимальное число записей в буфере, при котором запускается архивация (96%).
 * возвращает порог заполнения буфера
 */
static int buffer_threshold(void)
{
	int threshold;

	threshold = (BUFFER_CAPACITY * BUFFER_ARCHIVE_PERCENT) / BUFFER_PERCENT_SCALE;

	if (threshold < 1) {
		threshold = 1;
	}

	return threshold;
}

/*
 * Сохраняет одно событие в текстовый файл архива.
 * pevent - указатель на архивируемое событие
 * возвращает 1 при успешной записи, 0 при ошибке открытия/записи файла
 */
static int buffer_append_archive(const Event *pevent)
{
	FILE *pfile;

	if (pevent == NULL) {
		return 0;
	}

	pfile = fopen(ARCHIVE_FILE_NAME, "a");

	if (pfile == NULL) {
		return 0;
	}

	fprintf(pfile, "%02d:%02d %s %ld %ld\n", pevent->h, pevent->m, pevent->node, pevent->packets, pevent->drops);
	fclose(pfile);

	return 1;
}

/*
 * Инициализирует структуру буфера и сбрасывает счётчики статистики.
 * pbuf - указатель на буфер маршрутизатора
 */
void buffer_init(RouterBuffer *pbuf)
{
	if (pbuf == NULL) {
		return;
	}

	pbuf->count = 0;
	pbuf->received = 0;
	pbuf->duplicates = 0;
	pbuf->archived = 0;
}

/*
 * Обрабатывает входящее событие: проверяет на дубликат, помещает в буфер
 * и при достижении порога 96% архивирует содержимое буфера.
 * pbuf - указатель на буфер маршрутизатора
 * pevent - указатель на входящее событие
 * возвращает 1 при обработке, 0 при некорректных указателях
 */
int buffer_process(RouterBuffer *pbuf, const Event *pevent)
{
	int threshold;

	if (pbuf == NULL || pevent == NULL) {
		return 0;
	}

	pbuf->received++;

	/* Отбрасываем запись, если за последние 10 минут уже был дубликат по узлу и значению */
	if (event_is_duplicate(pevent, pbuf->items, pbuf->count)) {
		pbuf->duplicates++;
		return 1;
	}

	if (pbuf->count < BUFFER_CAPACITY) {
		pbuf->items[pbuf->count] = *pevent;
		pbuf->count++;
	}

	threshold = buffer_threshold();

	if (pbuf->count >= threshold) {
		buffer_flush(pbuf);
	}

	return 1;
}

/*
 * Переносит все накопленные в буфере записи в архив и очищает буфер.
 * pbuf - указатель на буфер маршрутизатора
 * возвращает количество записей, заархивированных за этот вызов
 */
int buffer_flush(RouterBuffer *pbuf)
{
	int i;
	int flushed;

	if (pbuf == NULL || pbuf->count <= 0) {
		return 0;
	}

	flushed = 0;

	for (i = 0; i < pbuf->count; i++) {
		if (buffer_append_archive(&pbuf->items[i])) {
			pbuf->archived++;
			flushed++;
		}
	}

	pbuf->count = 0;

	return flushed;
}

/*
 * Возвращает общее количество полученных программой записей.
 * pbuf - указатель на буфер маршрутизатора
 * возвращает число полученных записей
 */
int buffer_get_received(const RouterBuffer *pbuf)
{
	if (pbuf == NULL) {
		return 0;
	}

	return pbuf->received;
}

/*
 * Возвращает количество записей, отброшенных как дубликаты.
 * pbuf - указатель на буфер маршрутизатора
 * возвращает число дубликатов
 */
int buffer_get_duplicates(const RouterBuffer *pbuf)
{
	if (pbuf == NULL) {
		return 0;
	}

	return pbuf->duplicates;
}

/*
 * Возвращает количество записей, записанных в архив.
 * pbuf - указатель на буфер маршрутизатора
 * возвращает число заархивированных записей
 */
int buffer_get_archived(const RouterBuffer *pbuf)
{
	if (pbuf == NULL) {
		return 0;
	}

	return pbuf->archived;
}