#!/usr/bin/env python3
# Convert RSA-2048 PEM private key (IPL_CUST.pem) to Novatek rsa_pub.txt / rsa_priv.txt.
import re
import subprocess
import sys

E_LINE = "E = 0000000000000000000000000000000000000000000000000000000000010001"


def _hex_block(body):
    return re.sub(r"[^0-9a-fA-F]", "", body).lower()


def _norm_hex(val, want):
    if len(val) > want:
        val = val[-want:]
    elif len(val) < want:
        val = val.zfill(want)
    return val


def _parse_openssl_rsa_text(text):
    def grab(label):
        pat = label + r":\s*\n((?:[ \t]*[0-9a-f:]+[ \t]*\n)+)"
        m = re.search(pat, text, re.IGNORECASE)
        if not m:
            raise SystemExit("openssl output: missing " + label)
        return _hex_block(m.group(1))

    n = _norm_hex(grab("modulus"), 512)
    d = _norm_hex(grab("privateExponent"), 512)
    p = _norm_hex(grab("prime1"), 256)
    q = _norm_hex(grab("prime2"), 256)
    dp = _norm_hex(grab("exponent1"), 256)
    dq = _norm_hex(grab("exponent2"), 256)
    qp = _norm_hex(grab("coefficient"), 256)
    return n, d, p, q, dp, dq, qp


def write_rsa_txt(path, lines):
    # encrypt_sign_tool expects CRLF like vendor rsa_pub.txt (LF-only → N_count:511)
    with open(path, "wb") as f:
        f.write(("\r\n".join(lines) + "\r\n").encode("ascii"))


def pem_to_novatek(pem_path, pub_out, priv_out):
    text = subprocess.check_output(
        ["openssl", "rsa", "-in", pem_path, "-noout", "-text"],
        text=True,
        stderr=subprocess.STDOUT,
    )
    n, d, p, q, dp, dq, qp = _parse_openssl_rsa_text(text)
    write_rsa_txt(pub_out, ["N = %s" % n, E_LINE])
    write_rsa_txt(
        priv_out,
        [
            "N = %s" % n,
            "D = %s" % d,
            "P = %s" % p,
            "Q = %s" % q,
            "DP = %s" % dp,
            "DQ = %s" % dq,
            "QP = %s" % qp,
        ],
    )
    print("wrote", pub_out, priv_out, "(CRLF)")


def main():
    if len(sys.argv) not in (2, 4):
        print("usage: %s <IPL_CUST.pem> [rsa_pub_cust.txt rsa_priv_cust.txt]" % sys.argv[0], file=sys.stderr)
        sys.exit(1)
    pem = sys.argv[1]
    pub = sys.argv[2] if len(sys.argv) > 2 else "rsa_pub_cust.txt"
    priv = sys.argv[3] if len(sys.argv) > 3 else "rsa_priv_cust.txt"
    pem_to_novatek(pem, pub, priv)


if __name__ == "__main__":
    main()
