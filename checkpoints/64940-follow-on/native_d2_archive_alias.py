'''Use the stock first archive pathname without changing lookup precedence.'''
import hashlib

D2_ARCHIVE_NESTED = 'jak3ds/STR/SAISD2.STR'
D2_ARCHIVE_FLAT = 'jak3ds/SAISD2.STR'
D2_ARCHIVE_BYTES = 3905536
D2_ARCHIVE_SHA256 = 'b627b74251cd029b97f40bae1ec908a4a7dbe1e3a1cfe4a1b5268bde428f02b6'

def verified_d2_archive_alias(existing, nested):
    if D2_ARCHIVE_FLAT in existing:
        raise ValueError('Do not replace an existing flat D2 archive')
    if len(nested) != D2_ARCHIVE_BYTES or hashlib.sha256(nested).hexdigest() != D2_ARCHIVE_SHA256:
        raise ValueError('D2 archive is not the verified owner-local USA Rev 1 input')
    return D2_ARCHIVE_FLAT, nested
