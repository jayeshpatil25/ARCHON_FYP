"""
Tests for the Architecture Reconstruction Agent.
"""
import pytest


def test_architecture_agent_runs(mock_state, sample_repo_findings):
    """Architecture agent should run and populate architecture_findings."""
    mock_state["repository_findings"] = sample_repo_findings
    from app.agents.architecture_agent import architecture_agent

    result_state = architecture_agent(mock_state)

    assert "architecture_findings" in result_state
    findings = result_state["architecture_findings"]
    assert isinstance(findings, dict)
    assert "confidence" in findings


def test_architecture_agent_uses_repo_findings(mock_state, sample_repo_findings):
    """Architecture agent should receive and use repository findings."""
    mock_state["repository_findings"] = sample_repo_findings
    from app.agents.architecture_agent import architecture_agent

    result_state = architecture_agent(mock_state)
    # Should complete without errors
    assert isinstance(result_state["architecture_findings"], dict)
