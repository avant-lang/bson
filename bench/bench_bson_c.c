#include <bson/bson.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>

static int64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void build_small(bson_t *b, const bson_oid_t *oid) {
    bson_init(b);
    BSON_APPEND_OID(b, "_id", oid);
    BSON_APPEND_UTF8(b, "name", "Alice Johnson");
    BSON_APPEND_UTF8(b, "email", "alice@example.com");
    BSON_APPEND_INT32(b, "age", 34);
    BSON_APPEND_DOUBLE(b, "score", 98.75);
    BSON_APPEND_BOOL(b, "active", true);
    BSON_APPEND_DATE_TIME(b, "created_at", 1700000000000LL);
}

static void build_nested(bson_t *b, const bson_oid_t *oid, const uint8_t *blob) {
    bson_init(b);
    BSON_APPEND_OID(b, "_id", oid);
    BSON_APPEND_UTF8(b, "name", "Alice Johnson");
    bson_t addr;
    BSON_APPEND_DOCUMENT_BEGIN(b, "address", &addr);
    BSON_APPEND_UTF8(&addr, "street", "123 Main St");
    BSON_APPEND_UTF8(&addr, "city", "Metropolis");
    BSON_APPEND_UTF8(&addr, "zip", "10001");
    bson_append_document_end(b, &addr);
    bson_t tags;
    BSON_APPEND_ARRAY_BEGIN(b, "tags", &tags);
    const char *tv[8] = {"avant","bson","mongo","fast","pure","binary","codec","v1"};
    const char *tk[8] = {"0","1","2","3","4","5","6","7"};
    for (int i = 0; i < 8; i++) BSON_APPEND_UTF8(&tags, tk[i], tv[i]);
    bson_append_array_end(b, &tags);
    BSON_APPEND_BINARY(b, "payload", BSON_SUBTYPE_BINARY, blob, 256);
}

static int64_t walk_bson(const uint8_t *data, uint32_t len) {
    bson_t b;
    if (!bson_init_static(&b, data, len)) return 0;
    bson_iter_t it;
    int64_t cnt = 0;
    if (bson_iter_init(&it, &b)) {
        while (bson_iter_next(&it)) {
            cnt++;
            bson_type_t t = bson_iter_type(&it);
            if (t == BSON_TYPE_DOCUMENT || t == BSON_TYPE_ARRAY) {
                bson_iter_t sub;
                if (bson_iter_recurse(&it, &sub)) {
                    while (bson_iter_next(&sub)) cnt++;
                }
            }
        }
    }
    return cnt;
}

int main(void) {
    bson_oid_t oid;
    bson_oid_init_from_string(&oid, "507f1f77bcf86cd799439011");
    uint8_t blob[256];
    for (int i = 0; i < 256; i++) blob[i] = (uint8_t)i;

    bson_t small_b, nested_b;
    build_small(&small_b, &oid);
    build_nested(&nested_b, &oid, blob);
    const uint8_t *small_data = bson_get_data(&small_b);
    uint32_t small_len = small_b.len;
    const uint8_t *nested_data = bson_get_data(&nested_b);
    uint32_t nested_len = nested_b.len;

    const int n_small = 500000;
    const int n_nested = 100000;
    int64_t sink = 0;

    int64_t t0 = now_ms();
    for (int i = 0; i < n_small; i++) {
        bson_t b;
        build_small(&b, &oid);
        sink += b.len;
        bson_destroy(&b);
    }
    int64_t dt_enc_small = now_ms() - t0;

    int64_t t1 = now_ms();
    for (int i = 0; i < n_small; i++) {
        sink += walk_bson(small_data, small_len);
    }
    int64_t dt_dec_small = now_ms() - t1;

    int64_t t2 = now_ms();
    for (int i = 0; i < n_nested; i++) {
        bson_t b;
        build_nested(&b, &oid, blob);
        sink += b.len;
        bson_destroy(&b);
    }
    int64_t dt_enc_nested = now_ms() - t2;

    int64_t t3 = now_ms();
    for (int i = 0; i < n_nested; i++) {
        sink += walk_bson(nested_data, nested_len);
    }
    int64_t dt_dec_nested = now_ms() - t3;

    printf("c_libbson2: enc_small=%lldms dec_small=%lldms enc_nested=%lldms dec_nested=%lldms (sink=%lld)\n",
           (long long)dt_enc_small, (long long)dt_dec_small, (long long)dt_enc_nested, (long long)dt_dec_nested, (long long)sink);
    bson_destroy(&small_b);
    bson_destroy(&nested_b);
    return 0;
}
