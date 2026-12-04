/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /Commando/Library/PKPIPE.CPP                                $*
 *                                                                                             *
 *                      $Author:: Greg_h                                                      $*
 *                                                                                             *
 *                     $Modtime:: 7/22/97 11:37a                                              $*
 *                                                                                             *
 *                    $Revision:: 1                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   PKPipe::Encrypted_Key_Length -- Fetch the encrypted key length.                           *
 *   PKPipe::Key -- Submit a key to enable processing of data flow.                            *
 *   PKPipe::PKPipe -- Constructor for the public key pipe object.                             *
 *   PKPipe::Plain_Key_Length -- Returns the number of bytes to encrypt key.                   *
 *   PKPipe::Put -- Submit data to the pipe for processing.                                    *
 *   PKPipe::Put_To -- Chains one pipe to another.                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

// level-2 1.001: MERGED split module PKPIPE (0x207670..0x20794f): PKPipe::Put 0x207780 moved here verbatim from
// src/m85/src/pkpipe.cpp (OpenTS, GPL-3.0-or-later; its header above), which is removed.
// file name inferred from class name; not proven by a C:\RA2 string
// PKPIPE.CPP (level-2 reconstruction of GAME.EXE 1.001)
// Public-key encryption pipe: the first data through the pipe is a random Blowfish key that is
// encrypted (or decrypted) with a PKey; the rest of the data goes through a Blowfish pipe.
// RTTI .?AVPKPipe@@ (bases Pipe), vtable 0x793144:
//   0 scalar deleting dtor 0x6079b0, 1 Flush (Pipe 0x6066f0), 2 End (0x46c780),
//   3 Put_To(Pipe *) 0x6076d0, 4 Put 0x607780, 5 Put_To(Pipe &) 0x6079a0.
// Code range 0x607670..0x6079ff; PKSTRAW.CPP follows at 0x607a10.
// 0x607950 is the BlowPipe scalar deleting destructor (inline, emitted here as COMDAT).
// Member names are provisional (Westwood style); offsets come from the code.
#include <string.h>

// ---- local declarations (to be moved to headers by the integrator) ----

class Pipe {
public:
    Pipe() : ChainTo(0), ChainFrom(0) {}
    virtual ~Pipe();                                // 0x606640
    virtual int Flush();                            // 0x6066f0
    virtual int End() { return Flush(); }           // 0x46c780
    virtual void Put_To(Pipe * pipe);               // 0x606680
    void Put_To(Pipe & pipe) { Put_To(&pipe); }
    virtual int Put(void const * source, int slen); // 0x6066d0

    Pipe * ChainTo;         // +0x04
    Pipe * ChainFrom;       // +0x08
};

class Straw {
public:
    Straw() : ChainTo(0), ChainFrom(0) {}
    virtual ~Straw();                               // 0x6906b0
    virtual void Get_From(Straw * straw);           // 0x6906f0
    void Get_From(Straw & straw) { Get_From(&straw); }
    virtual int Get(void * source, int slen);       // 0x690740

    Straw * ChainTo;        // +0x04
    Straw * ChainFrom;      // +0x08
};

// Random number straw (RTTI .?AVRandomStraw@@, vtable 0x793d64); only Get is used here.
class RandomStraw : public Straw {
public:
    virtual int Get(void * source, int slen);       // 0x634c20
};

class BlowfishEngine {
public:
    ~BlowfishEngine();                              // 0x4354b0
};

enum { BLOWFISH_KEY_SIZE = 56 };

// RTTI .?AVBlowPipe@@, vtable 0x793160 (BLOWPIPE.CPP).
class BlowPipe : public Pipe {
public:
    typedef enum CryptControl { ENCRYPT, DECRYPT } CryptControl;
    BlowPipe(CryptControl control) : BF(0), Counter(0), Control(control) {}
    virtual ~BlowPipe() { delete BF; BF = 0; }
    virtual int Flush();                            // 0x435550
    virtual int Put(void const * source, int slen); // 0x435590
    void Key(void const * key, int length);         // 0x4356c0

    BlowfishEngine * BF;    // +0x0c
    char Buffer[8];         // +0x10
    int Counter;            // +0x18
    CryptControl Control;   // +0x1c
};

// Multi-precision integer of 64 32-bit digits (Int<64> in PK.CPP; provisional).
struct BigInt64 {
    unsigned long reg[64];
};

// Public key (PK.CPP), 0x204 bytes.
class PKey {
public:
    int Encrypt(void const * source, int slen, void * dest) const;  // 0x607100
    int Decrypt(void const * source, int slen, void * dest) const;  // 0x607230
    int Plain_Block_Size() const { return (BitPrecision - 1) / 8; }
    int Crypt_Block_Size() const { return Plain_Block_Size() + 1; }
    int Block_Count(int plaintext_length) const { return ((plaintext_length - 1) / Plain_Block_Size()) + 1; }

    BigInt64 Modulus;       // +0x000
    BigInt64 Exponent;      // +0x100
    int BitPrecision;       // +0x200
};

class PKPipe : public Pipe {
public:
    typedef Pipe BASECLASS;   // level-2 1.001: m85 pkpipe.h names (Put moved from m85 pkpipe.cpp)
    enum { MAX_KEY_BLOCK_SIZE = 256 };
    typedef enum CryptControl { ENCRYPT, DECRYPT } CryptControl;
    PKPipe(CryptControl control, RandomStraw & rnd);
    virtual void Put_To(Pipe * pipe);
    virtual void Put_To(Pipe & pipe) { Put_To(&pipe); }
    virtual int Put(void const * source, int length);
    void Key(PKey * key);

    int Encrypted_Key_Length() const;
    int Plain_Key_Length() const;

    bool IsGettingKey;      // +0x0c
    RandomStraw & Rand;     // +0x10
    BlowPipe BF;            // +0x14
    CryptControl Control;   // +0x34
    PKey * CipherKey;       // +0x38
    char Buffer[256];       // +0x3c
    int Counter;            // +0x13c
    int BytesLeft;          // +0x140
};

// ---- end of local declarations ----

// 0x607670
PKPipe::PKPipe(CryptControl control, RandomStraw & rnd) :
    IsGettingKey(true),
    Rand(rnd),
    BF((control == ENCRYPT) ? BlowPipe::ENCRYPT : BlowPipe::DECRYPT),
    Control(control),
    CipherKey(0),
    Counter(0),
    BytesLeft(0)
{
}

// 0x6076d0
void PKPipe::Put_To(Pipe * pipe)
{
    if (BF.ChainTo != pipe) {
        if (pipe != 0 && pipe->ChainFrom != 0) {
            pipe->ChainFrom->Put_To(0);
            pipe->ChainFrom = 0;
        }
        if (BF.ChainTo != 0) {
            BF.ChainTo->ChainFrom = 0;
        }
        BF.ChainTo = pipe;
        if (pipe != 0) {
            pipe->ChainFrom = &BF;
        }
        BF.ChainFrom = this;
        ChainTo = &BF;
    }
}

// 0x607720
void PKPipe::Key(PKey * key)
{
    if (key == 0) {
        Flush();
        IsGettingKey = false;
    }
    CipherKey = key;

    if (CipherKey != 0) {
        IsGettingKey = true;
        if (Control == DECRYPT) {
            Counter = BytesLeft = Encrypted_Key_Length();
        }
    }
}

// 0x607780 (level-2 1.001: moved from src/m85/src/pkpipe.cpp)
/***********************************************************************************************
 * PKPipe::Put -- Submit data to the pipe for processing.                                      *
 *                                                                                             *
 *    This routine (if processing as been enabled by a previous key submission) will           *
 *    encrypt or decrypt the data stream that passes through it. When encrypting, the data     *
 *    stream will increase in size by about 10% (bit it varies according to the key used).     *
 *                                                                                             *
 * INPUT:   source   -- Pointer to the data to be submitted to the pipe stream.                *
 *                                                                                             *
 *          length   -- The number of bytes submitted.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with the actual number of byte output at the final end of the pipe.        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/07/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
int PKPipe::Put(void const * source, int length)
{
	/*
	**	If the parameter seem illegal, then pass the pipe request to the
	**	next pipe in the chain and let them deal with it.
	*/
	if (source == NULL || length < 1 || CipherKey == NULL) {
		return(BASECLASS::Put(source, length));
	}

	int total = 0;

	/*
	**	Perform a special process if the this is the first part of the data flow. The special
	**	key must be processed first. After this initial key processing, the rest of the data flow
	**	is processed by the blowfish pipe and ignored by the PKPipe.
	*/
	if (IsGettingKey) {

		/*
		**	When encrypting, first make the key block and then pass the data through the
		**	normal blowfish processor.
		*/
		if (Control == ENCRYPT) {

			/*
			**	Generate the largest blowfish key possible.
			*/
			char buffer[MAX_KEY_BLOCK_SIZE];
			memset(buffer, '\0', sizeof(buffer));
			Rand.Get(buffer, BLOWFISH_KEY_SIZE);

			/*
			**	Encrypt the blowfish key (along with any necessary pad bytes).
			*/
			int didput = CipherKey->Encrypt(buffer, Plain_Key_Length(), Buffer);
			total += BASECLASS::Put(Buffer, didput);
			BF.Key(buffer, BLOWFISH_KEY_SIZE);

			IsGettingKey = false;

		} else {

			/*
			**	First try to accumulate a full key.
			*/
			int toget = (BytesLeft < length) ? BytesLeft : length;
			memmove(&Buffer[Counter-BytesLeft], source, toget);
			length -= toget;
			BytesLeft -= toget;
			source = (char *)source + toget;

			/*
			**	If a full key has been accumulated, then decrypt it and feed the
			**	key to the blowfish engine.
			*/
			if (BytesLeft == 0) {
				char buffer[MAX_KEY_BLOCK_SIZE];
				CipherKey->Decrypt(Buffer, Counter, buffer);
				BF.Key(buffer, BLOWFISH_KEY_SIZE);

				IsGettingKey = false;
			}
		}
	}

	/*
	**	If there are any remaining bytes to pipe through, then
	**	pipe them through now -- they will be processed by the
	**	blowfish engine.
	*/
	total += BASECLASS::Put(source, length);
	return(total);
}

// 0x6078f0
int PKPipe::Encrypted_Key_Length() const
{
    if (CipherKey == 0) return 0;
    return CipherKey->Block_Count(BLOWFISH_KEY_SIZE) * CipherKey->Crypt_Block_Size();
}

// 0x607920
int PKPipe::Plain_Key_Length() const
{
    if (CipherKey == 0) return 0;
    return CipherKey->Block_Count(BLOWFISH_KEY_SIZE) * CipherKey->Plain_Block_Size();
}
