"""
Comprehensive Analysis of Pharmacy Management B+ Tree System
Demonstrates ARCHON's improved capabilities with removed limitations
"""
import json
import sys
from pathlib import Path

# Add app to path
sys.path.insert(0, str(Path(__file__).parent))

from app.orchestrator.orchestrator import run_analysis


def analyze_pharmacy():
    """Run multiple analyses on the pharmacy repository to demonstrate capabilities."""
    
    queries = [
        # Architecture analysis
        "What is the overall architecture of this pharmacy management system?",
        
        # B+ Tree specific analysis
        "Analyze the B+ Tree implementation. What are the key data structures and algorithms used?",
        
        # Change impact analysis
        "What would be the impact of replacing the B+ Tree implementation with a hash table?",
        
        # Security analysis
        "What are the security vulnerabilities in this pharmacy management system?",
        
        # Performance analysis
        "Analyze the time complexity of key operations in the B+ Tree implementation.",
    ]
    
    results = []
    
    for i, query in enumerate(queries, 1):
        print(f"\n{'='*80}")
        print(f"ANALYSIS {i}/{len(queries)}")
        print(f"{'='*80}")
        print(f"Query: {query}")
        print(f"{'='*80}\n")
        
        try:
            decision = run_analysis(
                repository_name="pharmacy",
                user_query=query,
                repository_path="data/repositories/pharmacy"
            )
            
            # Display key results
            print(f"\n📊 RECOMMENDATION:")
            print(f"   {decision.recommendation[:500]}...")
            print(f"\n💡 REASONING:")
            print(f"   {decision.reasoning[:500]}...")
            print(f"\n🎯 CONFIDENCE: {decision.confidence:.2%}")
            print(f"\n⏱️  Processing Time: {decision.processing_time_seconds:.2f}s")
            
            if decision.affected_components:
                print(f"\n📦 AFFECTED COMPONENTS:")
                for comp in decision.affected_components[:5]:
                    print(f"   • {comp}")
            
            if decision.risks:
                print(f"\n⚠️  RISKS:")
                for risk in decision.risks[:3]:
                    print(f"   • [{risk.level}] {risk.description[:100]}...")
            
            # Store for report generation
            results.append({
                "query": query,
                "decision": decision.model_dump()
            })
            
        except Exception as e:
            print(f"\n❌ ERROR: {e}")
            results.append({
                "query": query,
                "error": str(e)
            })
    
    # Save comprehensive report
    report_path = Path("pharmacy_comprehensive_analysis.json")
    with open(report_path, "w") as f:
        json.dump(results, f, indent=2, default=str)
    
    print(f"\n{'='*80}")
    print(f"✅ Comprehensive analysis complete!")
    print(f"📄 Full report saved to: {report_path.absolute()}")
    print(f"{'='*80}\n")
    
    return results


if __name__ == "__main__":
    analyze_pharmacy()
