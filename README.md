```mermaid
gitGraph
       checkout main
       commit
       branch qa
       branch development
       branch feature/feature1
       checkout feature/feature1
       commit
       checkout development
       merge feature/feature1
       branch feature/feature2
       checkout qa
       merge development
       branch bug/bug1
       commit
       checkout qa
       merge bug/bug1
       checkout main
       merge qa
       checkout development
       merge qa
       checkout feature/feature2
       commit
       merge development
       checkout development
       merge feature/feature2
       checkout qa
       merge development
       checkout main
       merge qa

```