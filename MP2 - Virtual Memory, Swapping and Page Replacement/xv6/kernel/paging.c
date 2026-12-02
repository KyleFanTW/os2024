#include "param.h"
#include "types.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "proc.h"

/* NTU OS 2024 */
/* Allocate eight consecutive disk blocks. */
/* Save the content of the physical page in the pte */
/* to the disk blocks and save the block-id into the */
/* pte. */
char *swap_page_from_pte(pte_t *pte) {
  char *pa = (char*) PTE2PA(*pte);
  uint dp = balloc_page(ROOTDEV);

  write_page_to_disk(ROOTDEV, pa, dp); // write this page to disk
  *pte = (BLOCKNO2PTE(dp) | PTE_FLAGS(*pte) | PTE_S) & ~PTE_V;

  return pa;
}

/* NTU OS 2024 */
/* Page fault handler */
int handle_pgfault() {
  /* Find the address that caused the fault */
  uint64 va = r_stval();
  uint64 faultaddr = PGROUNDDOWN(va);
  //printf("Page fault at va = %p, faultaddr = %p\n", va, faultaddr);
  struct proc *p = myproc();
  pte_t *pte = walk(p->pagetable, faultaddr, 0);
  //printf("PTE = %p\n", pte);
  begin_op();
  if (pte != 0) {
    if ((*pte & PTE_S) == 0) {
      uint64 pa = (uint64)kalloc();
      memset((void*)pa, 0, PGSIZE);
      mappages(p->pagetable, faultaddr, PGSIZE, pa, PTE_U | PTE_R | PTE_W | PTE_X);
    }
    else {
      uint64 pa = (uint64)kalloc();
      //printf("Swap page from pte\n");

      memset((void*)pa, 0, PGSIZE);
      //printf("pa = %p\n", pa);
      uint64 blockno = PTE2BLOCKNO(*pte);
      //printf("blockno = %p\n", blockno);
      read_page_from_disk(ROOTDEV, pa, blockno);
      //printf("Read page from disk\n");
      mappages(p->pagetable, faultaddr, PGSIZE, (uint64)pa, PTE_FLAGS(*pte) & ~PTE_S | PTE_V);
      //printf("Mapped page\n");
      bfree_page(ROOTDEV, blockno);
    }
  }
  end_op();

  //printf("Page fault handled\n");
  
}
