/* Автор: Плахута А.А. , бТИИ-262 */

#ifndef _BUFFER_H
#define _BUFFER_H

/*
 * Модуль буферизации событий и архивации при заполнении на 96%:
 * buffer_init - инициализирует буфер и счётчики статистики
 * buffer_process - проверяет дубликаты, добавляет событие и запускает архивацию при пороге 96%
 * buffer_flush - переносит накопленные записи в архив и очищает буфер
 * buffer_get_received - возвращает число полученных записей
 * buffer_get_duplicates - возвращает число записей, отброшенных как дубликаты
 * buffer_get_archived - возвращает число записей, записанных в архив
 */

#include "event.h"

#define BUFFER_CAPACITY 25
#define BUFFER_ARCHIVE_PERCENT 96
#define BUFFER_PERCENT_SCALE 100

typedef struct RouterBuffer {
	Event items[BUFFER_CAPACITY];    /* массив событий в буфере */
	int count;                       /* текущее число записей в буфере */
	int received;                    /* всего получено записей */
	int duplicates;                  /* отброшено как дубликаты */
	int archived;                    /* записано в архив */
} RouterBuffer;

void buffer_init(RouterBuffer *pbuf);
int buffer_process(RouterBuffer *pbuf, const Event *pevent);
int buffer_flush(RouterBuffer *pbuf);
int buffer_get_received(const RouterBuffer *pbuf);
int buffer_get_duplicates(const RouterBuffer *pbuf);
int buffer_get_archived(const RouterBuffer *pbuf);

#endif