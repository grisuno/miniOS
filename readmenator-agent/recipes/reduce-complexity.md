# Recipe: Reduce File Complexity

Target hotspot: `arch/common/libc/stdio.h`
(complexity 0.0, centrality 1.0)

1. Read dependents: `grep -n 'arch/common/libc/stdio.h' readmenator-agent/ARCHITECTURE*.md`
2. Extract functions/classes into new files in the same subsystem
3. Update imports
4. Regenerate: `readmenator .`
