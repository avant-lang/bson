require "bson"

oid = BSON::ObjectId.new("507f1f77bcf86cd799439011")
blob = Bytes.new(256) { |i| i.to_u8 }
ts = Time.unix_ms(1700000000000_i64)

def build_small(oid, ts)
  BSON.build do |b|
    b["_id"] = oid
    b["name"] = "Alice Johnson"
    b["email"] = "alice@example.com"
    b["age"] = 34
    b["score"] = 98.75
    b["active"] = true
    b["created_at"] = ts
  end
end

def build_nested(oid, blob)
  BSON.build do |b|
    b["_id"] = oid
    b["name"] = "Alice Johnson"
    b.document("address") do
      b["street"] = "123 Main St"
      b["city"] = "Metropolis"
      b["zip"] = "10001"
    end
    b.array("tags") do
      %w[avant bson mongo fast pure binary codec v1].each_with_index do |t, i|
        b[i.to_s] = t
      end
    end
    b["payload"] = BSON::Binary.new(BSON::Binary::SubType::Generic, blob)
  end
end

small_bytes = build_small(oid, ts).data
nested_bytes = build_nested(oid, blob).data

n_small = 500_000
n_nested = 100_000
sink = 0_i64

t0 = Time.monotonic
n_small.times do
  b = build_small(oid, ts)
  sink += b.size
end
dt_enc_small = (Time.monotonic - t0).total_milliseconds.to_i64

t1 = Time.monotonic
n_small.times do
  b = BSON.view(small_bytes)
  b.each { |_k, _v| sink += 1 }
end
dt_dec_small = (Time.monotonic - t1).total_milliseconds.to_i64

t2 = Time.monotonic
n_nested.times do
  b = build_nested(oid, blob)
  sink += b.size
end
dt_enc_nested = (Time.monotonic - t2).total_milliseconds.to_i64

t3 = Time.monotonic
n_nested.times do
  b = BSON.view(nested_bytes)
  b.each do |_k, v|
    sink += 1
    if v.is_a?(BSON)
      v.each { |_sk, _sv| sink += 1 }
    end
  end
end
dt_dec_nested = (Time.monotonic - t3).total_milliseconds.to_i64

puts "crystal_bson_cr: enc_small=#{dt_enc_small}ms dec_small=#{dt_dec_small}ms enc_nested=#{dt_enc_nested}ms dec_nested=#{dt_dec_nested}ms (sink=#{sink})"
