"""
Tests for the Decision Synthesizer Agent and full pipeline.
"""
import pytest


def test_synthesizer_agent_runs(mock_state, sample_repo_findings):
    """Synthesizer should produce a final_decision dict."""
    mock_state["repository_findings"] = sample_repo_findings
    mock_state["architecture_findings"] = {"components": [], "confidence": 0.5}
    mock_state["history_findings"] = {"decisions": [], "overall_confidence": 0.3}
    mock_state["impact_findings"] = {"direct_impact": [], "indirect_impact": [], "confidence": 0.5}
    mock_state["security_findings"] = {"risks": [], "confidence": 0.4}

    from app.agents.synthesizer_agent import synthesizer_agent

    result_state = synthesizer_agent(mock_state)

    assert "final_decision" in result_state
    decision = result_state["final_decision"]
    assert isinstance(decision, dict)
    assert "recommendation" in decision
    assert "confidence" in decision


def test_synthesizer_includes_agent_findings(mock_state, sample_repo_findings):
    """Final decision should embed raw agent findings for traceability."""
    mock_state["repository_findings"] = sample_repo_findings
    mock_state["architecture_findings"] = {}
    mock_state["history_findings"] = {}
    mock_state["impact_findings"] = {}
    mock_state["security_findings"] = {}

    from app.agents.synthesizer_agent import synthesizer_agent

    result_state = synthesizer_agent(mock_state)
    decision = result_state["final_decision"]
    assert "agent_findings" in decision
    assert "repository" in decision["agent_findings"]


def test_full_pipeline_smoke(mock_state):
    """Smoke test: run the entire LangGraph pipeline without crashing."""
    from app.orchestrator.orchestrator import run_analysis

    decision = run_analysis(
        repository_name="test-repo",
        user_query="Replace Redis with DynamoDB",
    )

    assert decision is not None
    assert decision.query == "Replace Redis with DynamoDB"
    assert decision.repository == "test-repo"
    assert isinstance(decision.confidence, float)
    assert isinstance(decision.errors if hasattr(decision, "errors") else [], list)
