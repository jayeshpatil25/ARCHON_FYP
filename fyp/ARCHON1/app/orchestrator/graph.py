"""
ARCHON LangGraph Pipeline
Builds the optimized parallel + sequential agent graph:

START → [repository || historian] → architecture → [impact || security] → synthesizer → END
"""
import logging

from langgraph.graph import StateGraph, END

from app.models.state import ArchonState
from app.agents.repository_agent import repository_agent
from app.agents.architecture_agent import architecture_agent
from app.agents.historian_agent import historian_agent
from app.agents.impact_agent import impact_agent
from app.agents.security_agent import security_agent
from app.agents.synthesizer_agent import synthesizer_agent

logger = logging.getLogger(__name__)


def _parallel_phase_1_complete(state: ArchonState) -> bool:
    """Check if parallel phase 1 (repository + historian) is complete."""
    return bool(state.get("repository_findings")) and bool(state.get("history_findings"))


def _parallel_phase_2_complete(state: ArchonState) -> bool:
    """Check if parallel phase 2 (impact + security) is complete."""
    return bool(state.get("impact_findings")) and bool(state.get("security_findings"))


def build_graph():
    """
    Construct and compile the LangGraph StateGraph for ARCHON with parallel execution.
    Returns a compiled runnable graph.
    
    Pipeline structure:
    1. Phase 1 (parallel): repository + historian
    2. Phase 2 (sequential): architecture (needs repository findings)
    3. Phase 3 (parallel): impact + security (need architecture findings)
    4. Phase 4 (sequential): synthesizer (needs all findings)
    """
    builder = StateGraph(ArchonState)

    # Register all agent nodes
    builder.add_node("repository", repository_agent)
    builder.add_node("historian", historian_agent)
    builder.add_node("architecture", architecture_agent)
    builder.add_node("impact", impact_agent)
    builder.add_node("security", security_agent)
    builder.add_node("synthesizer", synthesizer_agent)

    # Phase 1: Parallel execution - repository and historian can run independently
    builder.set_entry_point("repository")
    builder.add_edge("repository", "architecture")
    
    # Historian runs in parallel with repository
    builder.set_entry_point("historian")
    builder.add_edge("historian", "architecture")
    
    # Phase 2: Architecture agent (needs repository findings)
    builder.add_edge("architecture", "impact")
    builder.add_edge("architecture", "security")
    
    # Phase 3: Impact and security run in parallel
    builder.add_edge("impact", "synthesizer")
    builder.add_edge("security", "synthesizer")
    
    # Phase 4: Synthesizer (needs all findings)
    builder.add_edge("synthesizer", END)

    return builder.compile()


# Singleton compiled graph
_graph = None


def get_graph():
    global _graph
    if _graph is None:
        _graph = build_graph()
    return _graph
