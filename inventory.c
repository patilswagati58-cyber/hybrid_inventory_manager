/*
 * inventory.c  –  C backend for the Hybrid Inventory Manager
 *
 * Storage layout: a flat binary file (inventory.dat) where each record
 * occupies exactly sizeof(Item) bytes.  Records are never physically
 * removed; deletion is a soft-delete (is_deleted = 1).  fseek is used
 * to jump directly to any record for O(1) updates/deletes.
 */

#include "inventory.h"

#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Internal helpers                                                     */
/* ------------------------------------------------------------------ */

/* Return the total number of records (active + deleted) in the file.  */
static long record_count(FILE *fp)
{
    if (fseek(fp, 0L, SEEK_END) != 0)
        return -1L;

    long size = ftell(fp);
    if (size < 0)
        return -1L;

    return size / (long)sizeof(Item);
}

/* Seek to the byte offset of record index i (0-based).               */
static int seek_to(FILE *fp, long i)
{
    return fseek(fp, i * (long)sizeof(Item), SEEK_SET);
}

/* Read the record at index i into *out.  Returns 1 on success.       */
static int read_record(FILE *fp, long i, Item *out)
{
    if (seek_to(fp, i) != 0)
        return 0;
    return (fread(out, sizeof(Item), 1, fp) == 1);
}

/* Write *item at index i.  Returns 1 on success.                     */
static int write_record(FILE *fp, long i, const Item *item)
{
    if (seek_to(fp, i) != 0)
        return 0;
    return (fwrite(item, sizeof(Item), 1, fp) == 1);
}

/* Check whether id already exists (active or deleted). Returns index
   >= 0 if found, -1 if not found.                                    */
static long find_index(FILE *fp, int id)
{
    long n = record_count(fp);
    if (n <= 0)
        return -1L;

    Item tmp;
    for (long i = 0; i < n; i++) {
        if (!read_record(fp, i, &tmp))
            continue;
        if (tmp.id == id)
            return i;
    }
    return -1L;
}

/* ------------------------------------------------------------------ */
/* Public API                                                           */
/* ------------------------------------------------------------------ */

int add_item(const Item item)
{
    /* Reject non-positive IDs up front */
    if (item.id <= 0)
        return 0;

    /* Open for read+write if exists, else create */
    FILE *fp = fopen(INVENTORY_FILE, "r+b");
    if (!fp) {
        fp = fopen(INVENTORY_FILE, "w+b");
        if (!fp)
            return 0;
    }

    /* Duplicate-ID check (active AND deleted records) */
    if (find_index(fp, item.id) >= 0) {
        fclose(fp);
        return 0;   /* duplicate */
    }

    /* Append at end */
    long n = record_count(fp);
    if (n < 0) {
        fclose(fp);
        return 0;
    }

    int ok = write_record(fp, n, &item);
    fclose(fp);
    return ok;
}

int get_item(int id, Item *out)
{
    if (!out || id <= 0)
        return 0;

    FILE *fp = fopen(INVENTORY_FILE, "rb");
    if (!fp)
        return 0;

    long idx = find_index(fp, id);
    int ok = 0;
    if (idx >= 0) {
        Item tmp;
        if (read_record(fp, idx, &tmp) && !tmp.is_deleted) {
            *out = tmp;
            ok = 1;
        }
    }

    fclose(fp);
    return ok;
}

int update_item(int id, const Item *updated)
{
    if (!updated || id <= 0)
        return 0;

    FILE *fp = fopen(INVENTORY_FILE, "r+b");
    if (!fp)
        return 0;

    long idx = find_index(fp, id);
    int ok = 0;
    if (idx >= 0) {
        Item existing;
        if (read_record(fp, idx, &existing) && !existing.is_deleted) {
            /* Preserve the original id and deleted-flag */
            Item patched      = *updated;
            patched.id        = id;
            patched.is_deleted = 0;
            ok = write_record(fp, idx, &patched);
        }
    }

    fclose(fp);
    return ok;
}

int delete_item(int id)
{
    if (id <= 0)
        return 0;

    FILE *fp = fopen(INVENTORY_FILE, "r+b");
    if (!fp)
        return 0;

    long idx = find_index(fp, id);
    int ok = 0;
    if (idx >= 0) {
        Item tmp;
        if (read_record(fp, idx, &tmp) && !tmp.is_deleted) {
            tmp.is_deleted = 1;
            ok = write_record(fp, idx, &tmp);
        }
    }

    fclose(fp);
    return ok;
}

int list_items(Item *buffer, int max_items)
{
    if (!buffer || max_items <= 0)
        return 0;

    FILE *fp = fopen(INVENTORY_FILE, "rb");
    if (!fp)
        return 0;

    long n     = record_count(fp);
    int  count = 0;
    Item tmp;

    for (long i = 0; i < n && count < max_items; i++) {
        if (!read_record(fp, i, &tmp))
            continue;
        if (!tmp.is_deleted)
            buffer[count++] = tmp;
    }

    fclose(fp);
    return count;
}
