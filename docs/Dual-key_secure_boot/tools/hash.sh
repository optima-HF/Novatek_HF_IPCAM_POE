#!/bin/bash
# SHA256(byte-reverse(N)) from RSA PEM (OTP Key1 / IPL_CUST Key2).
# Default: only needed result files under ./hash_out/
# Verbose: also save intermediate files.
# Usage: ./hash.sh [1|2|all] [-v]
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$SCRIPT_DIR"

KEY1_PEM="${KEY1_PEM:-private_key_1.key}"
KEY2_PEM="${KEY2_PEM:-private_key_2.key}"
OUT_DIR="${OUT_DIR:-hash_out}"
VERBOSE=0
TMP_DIR=""

usage() {
	cat <<EOF
usage: $0 [1|2|all] [-v]

  1 / key1     Key1 OTP
  2 / key2     Key2 NKEY_HASH
  all          Key1 + Key2
  -v           also save intermediate files

default: $0 1
KEY1_PEM KEY2_PEM OUT_DIR can be overridden by environment variables.
EOF
}

cleanup() {
	if [[ -n "${TMP_DIR}" && -d "${TMP_DIR}" ]]; then
		rm -rf "${TMP_DIR}"
	fi
}
trap cleanup EXIT

need_cmd() {
	command -v "$1" >/dev/null 2>&1 || {
		echo "error: missing command: $1" >&2
		exit 1
	}
}

remove_intermediates_for() {
	local prefix="$1"
	rm -f \
		"$OUT_DIR/${prefix}_modulus.hex" \
		"$OUT_DIR/${prefix}_modulus.bin" \
		"$OUT_DIR/${prefix}_modulus_rev.bin" \
		"$OUT_DIR/${prefix}_sha256_3a.hex" \
		"$OUT_DIR/${prefix}_sha256_3b.hex" \
		"$OUT_DIR/${prefix}_report.txt"
	if [[ "$prefix" == "key2" ]]; then
		rm -f "$OUT_DIR/nkey_hash.env"
	fi
}

save_verbose_files() {
	local prefix="$1"
	local n_hex="$2"
	local n_bin="$3"
	local n_rev="$4"
	local hash3a="$5"
	local hash3b="$6"

	cp -f "$n_hex" "$OUT_DIR/${prefix}_modulus.hex"
	cp -f "$n_bin" "$OUT_DIR/${prefix}_modulus.bin"
	cp -f "$n_rev" "$OUT_DIR/${prefix}_modulus_rev.bin"
	echo "$hash3a" > "$OUT_DIR/${prefix}_sha256_3a.hex"
	echo "$hash3b" > "$OUT_DIR/${prefix}_sha256_3b.hex"
}

run_one() {
	local which_key="$1"
	local PEM label prefix
	local n_hex n_bin n_rev hash3a="" hash3b
	local report=""

	case "$which_key" in
	1) PEM="$KEY1_PEM" ; label="Key1 (OTP / Loader)" ; prefix="key1" ;;
	2) PEM="$KEY2_PEM" ; label="Key2 / IPL_CUST (NKEY_HASH)" ; prefix="key2" ;;
	*) return 1 ;;
	esac

	if [[ ! -f "$PEM" ]]; then
		echo "error: PEM not found: $PEM" >&2
		return 1
	fi

	mkdir -p "$OUT_DIR"
	n_hex="$TMP_DIR/${prefix}_n.hex"
	n_bin="$TMP_DIR/${prefix}_n.bin"
	n_rev="$TMP_DIR/${prefix}_n_rev.bin"

	openssl rsa -in "$PEM" -modulus -noout | sed 's/^Modulus=//' | tr -d '\r\n' | tr 'A-F' 'a-f' > "$n_hex"
	xxd -r -p "$n_hex" > "$n_bin"
	python3 -c "d=open('$n_bin','rb').read(); open('$n_rev','wb').write(d[::-1])"

	hash3b=$(openssl dgst -sha256 -binary "$n_rev" | xxd -p -c 32 | tr -d '\n')

	if [[ "$VERBOSE" == "1" ]]; then
		hash3a=$(openssl dgst -sha256 -binary "$n_bin" | xxd -p -c 32 | tr -d '\n')
		save_verbose_files "$prefix" "$n_hex" "$n_bin" "$n_rev" "$hash3a" "$hash3b"
		report="$OUT_DIR/${prefix}_report.txt"
	else
		remove_intermediates_for "$prefix"
	fi

	{
		echo "=== $label ==="
		echo "PEM: $PEM"
		if [[ "$VERBOSE" == "1" ]]; then
			echo "time: $(date -Iseconds 2>/dev/null || date)"
			echo
			echo "--- 3a SHA256(N) ---"
			echo "3a hex: $hash3a"
			echo
			echo "--- 3b SHA256(reverse N) ---"
			echo "3b hex (64): $hash3b"
			echo
		fi

		if [[ "$which_key" == "1" ]]; then
			echo "${hash3b:0:32}" > "$OUT_DIR/key1_otp_id1.hex"
			echo "${hash3b:32:32}" > "$OUT_DIR/key1_otp_id2.hex"
			cat > "$OUT_DIR/key1_otp_summary.txt" <<EOF
# Key1 OTP (3b), 16 bytes per id — for sysinfo_test / efuse
id=1: ${hash3b:0:32}
id=2: ${hash3b:32:32}
full_3b: $hash3b
EOF
			echo "OTP id=1: ${hash3b:0:32}"
			echo "OTP id=2: ${hash3b:32:32}"
			echo "saved: $OUT_DIR/key1_otp_summary.txt"
			echo "saved: $OUT_DIR/key1_otp_id1.hex"
			echo "saved: $OUT_DIR/key1_otp_id2.hex"
		else
			echo "$hash3b" > "$OUT_DIR/key2_nkey_hash.hex"
			echo "$hash3b" | xxd -r -p > "$OUT_DIR/n_key_hash"
			if [[ "$VERBOSE" == "1" ]]; then
				echo "NKEY_HASH=$hash3b" > "$OUT_DIR/nkey_hash.env"
				echo "export NKEY_HASH=$hash3b" >> "$OUT_DIR/nkey_hash.env"
			fi
			echo "NKEY_HASH=$hash3b"
			echo "saved: $OUT_DIR/key2_nkey_hash.hex"
			echo "saved: $OUT_DIR/n_key_hash  ($(wc -c < "$OUT_DIR/n_key_hash") bytes)"
		fi

		if [[ "$VERBOSE" == "1" ]]; then
			echo
			echo "verbose files saved under $OUT_DIR/"
		fi
	} | if [[ "$VERBOSE" == "1" ]]; then tee "$report"; else cat; fi
}

need_cmd openssl
need_cmd xxd
need_cmd python3

which_key=""
for arg in "$@"; do
	case "$arg" in
	-v|--verbose|verbose|full|debug)
		VERBOSE=1
		;;
	1|key1|KEY1)
		which_key=1
		;;
	2|key2|KEY2)
		which_key=2
		;;
	all|both)
		which_key=all
		;;
	-h|--help|help)
		usage
		exit 0
		;;
	*)
		echo "error: unknown argument: $arg" >&2
		usage >&2
		exit 1
		;;
	esac
done

which_key="${which_key:-1}"
TMP_DIR="$(mktemp -d)"

case "$which_key" in
1) run_one 1 ;;
2) run_one 2 ;;
all)
	run_one 1
	echo
	run_one 2
	;;
esac
