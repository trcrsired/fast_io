export namespace fast_io
{
    using ::fast_io::crc32_context;
    using ::fast_io::crc32c_context;
    using ::fast_io::aes_ctx;
    using ::fast_io::aes128;
    using ::fast_io::aes192;
    using ::fast_io::aes256;
    using ::fast_io::ed25519;
    using ::fast_io::sha256_context;
    using ::fast_io::sha512_context;
    using ::fast_io::sha3_224_context;
    using ::fast_io::sha3_256_context;
    using ::fast_io::sha3_384_context;
    using ::fast_io::sha3_512_context;
    using ::fast_io::shake128_context;
    using ::fast_io::shake256_context;
    using ::fast_io::hmac_context;
    using ::fast_io::hmac_once_to_ptr;
    using ::fast_io::chacha20_poly1305_seal_to_ptr;
    using ::fast_io::chacha20_poly1305_open_to_ptr;
    using ::fast_io::aes_gcm_seal_to_ptr;
    using ::fast_io::aes_gcm_open_to_ptr;
    namespace diffie_hellman
    {
        using ::fast_io::diffie_hellman::x25519;
    }
    namespace curve25519
    {
        using ::fast_io::curve25519::field_number;
        using ::fast_io::curve25519::edp_blinding_context;
        using ::fast_io::curve25519::ed25519_verify_context;
        using ::fast_io::curve25519::default_blinding;
    }
    namespace ecc
    {
        using ::fast_io::ecc::secp256r1;
        using ::fast_io::ecc::secp384r1;
        using ::fast_io::ecc::secp521r1;
        using ::fast_io::ecc::ecdsa_verify_to_ptr;
        using ::fast_io::ecc::ecdsa_sign_to_ptr;
        using ::fast_io::ecc::ecdsa_sign_rfc6979_to_ptr;
        using ::fast_io::ecc::ecdsa_rfc6979_drbg;
    }
}