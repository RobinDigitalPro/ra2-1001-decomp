# Address convergence

| Build | .text | .rdata | .data | .bss | .rsrc | Total starts at retail | Equal bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| Round 13 | 3568 | 427 | 4011 | 0 | 0 | 8006 | 715609 |
| math14A | 3568 | 427 | 4011 | 0 | 0 | 8006 | 695154 |
| ion14fix | 3568 | 427 | 4013 | 0 | 0 | 8008 | 715606 |
| combo14A | 3568 | 427 | 4013 | 0 | 0 | 8008 | 695151 |
| clean14A | 3568 | 427 | 4013 | 0 | 0 | 8008 | 695151 |

| Build | .data RVA | .data virtual size | .data raw size | .rsrc RVA |
|---|---:|---:|---:|---:|
| Retail | 0x3b4000 | 0x35de44 | 0x65000 | 0x712000 |
| Round 13 | 0x3b4000 | 0x35bbe4 | 0x65000 | 0x710000 |
| math14A | 0x3b4000 | 0x35cbe4 | 0x66000 | 0x711000 |
| ion14fix | 0x3b4000 | 0x35bbe4 | 0x65000 | 0x710000 |
| combo14A | 0x3b4000 | 0x35cbe4 | 0x66000 | 0x711000 |
| clean14A | 0x3b4000 | 0x35cbe4 | 0x66000 | 0x711000 |
