<?php
/**
 * @Entity
 * @Table(name="test")
 */
class Test
{
    /**
     * @Id
     * @Column(type="integer")
     * @GeneratedValue
     */
    private $id;


    /**
     * @ManyToOne(targetEntity="Report", inversedBy="tests")
     * @JoinColumn(name="report", referencedColumnName="id")
     */
    private $report;

    /** @Column(type="string") */
    private $title;

    /** @Column(type="string") */
    private $description;

    /** @Column(type="string") */
    private $unit;

    /** @Column(type="float") */
    private $min;

    /** @Column(type="float") */
    private $max;

    /** @Column(type="float") */
    private $result;

    /** @Column(type="datetime") */
    private $created;

    /** @Column(type="datetime") */
    private $finished;

    /** @Column(type="float") */
    private $expected;

    /**
     * Set id
     *
     * @param integer $id
     *
     * @return Test
     */
    public function setId($id)
    {
        $this->id = $id;

        return $this;
    }

    /**
     * Get id
     *
     * @return integer
     */
    public function getId()
    {
        return $this->id;
    }

    /**
     * Set title
     *
     * @param string $title
     *
     * @return Test
     */
    public function setTitle($title)
    {
        $this->title = $title;

        return $this;
    }

    /**
     * Get title
     *
     * @return string
     */
    public function getTitle()
    {
        return $this->title;
    }

    /**
     * Set description
     *
     * @param string $description
     *
     * @return Test
     */
    public function setDescription($description)
    {
        $this->description = $description;

        return $this;
    }

    /**
     * Get description
     *
     * @return string
     */
    public function getDescription()
    {
        return $this->description;
    }

    /**
     * Set unit
     *
     * @param string $unit
     *
     * @return Test
     */
    public function setUnit($unit)
    {
        $this->unit = $unit;

        return $this;
    }

    /**
     * Get unit
     *
     * @return string
     */
    public function getUnit()
    {
        return $this->unit;
    }

    /**
     * Set min
     *
     * @param float $min
     *
     * @return Test
     */
    public function setMin($min)
    {
        $this->min = $min;

        return $this;
    }

    /**
     * Get min
     *
     * @return float
     */
    public function getMin()
    {
        return $this->min;
    }

    /**
     * Set max
     *
     * @param float $max
     *
     * @return Test
     */
    public function setMax($max)
    {
        $this->max = $max;

        return $this;
    }

    /**
     * Get max
     *
     * @return float
     */
    public function getMax()
    {
        return $this->max;
    }

    /**
     * Set result
     *
     * @param float $result
     *
     * @return Test
     */
    public function setResult($result)
    {
        $this->result = $result;

        return $this;
    }

    /**
     * Get result
     *
     * @return float
     */
    public function getResult()
    {
	if($this->getRequirement() == "Ok") {
            return ($this->result === $this->getExpected()) ? "Ok" : "Fail";
        }

        return $this->result;
    }

    /**
     * Set created
     *
     * @param \DateTime $created
     *
     * @return Test
     */
    public function setCreated($created)
    {
        $this->created = $created;

        return $this;
    }

    /**
     * Get created
     *
     * @return \DateTime
     */
    public function getCreated()
    {
        return $this->created;
    }

    /**
     * Set finished
     *
     * @param \DateTime $finished
     *
     * @return Test
     */
    public function setFinished($finished)
    {
        $this->finished = $finished;

        return $this;
    }

    /**
     * Get finished
     *
     * @return \DateTime
     */
    public function getFinished()
    {
        return $this->finished;
    }

    /**
     * Set expected
     *
     * @param float $expected
     *
     * @return Test
     */
    public function setExpected($expected)
    {
        $this->expected = $expected;

        return $this;
    }

    /**
     * Get expected
     *
     * @return float
     */
    public function getExpected()
    {
        return $this->expected;
    }

    /**
     * Set report
     *
     * @param \Report $report
     *
     * @return Test
     */
    public function setReport(\Report $report = null)
    {
        $this->report = $report;

        return $this;
    }

    /**
     * Get report
     *
     * @return \Report
     */
    public function getReport()
    {
        return $this->report;
    }

    public function getRequirement()
    {
        if($this->getMin() == $this->getExpected() && $this->getMax() == $this->getExpected())
            return("Ok");

        if(round($this->getExpected() - $this->getMin(), 2) == round($this->getMax() - $this->getExpected(), 2))
            return $this->getExpected() . $this->getUnit() . ' (+/-' . number_format(($this->getExpected() - $this->getMin()), 2, ",", ".") . $this->getUnit() . ')';

	return $this->getExpected() . $this->getUnit() . ' (' . (round($this->getMin(), 2)) . $this->getUnit() . '-' . (round($this->getMax(), 2)) . $this->getUnit() . ')';
    }

    public function isInRange()
    {
        if($this->getRequirement() == "Ok") {
	    if($this->getResult() == "Ok") return true;
	    return false;
        }

        return ($this->getResult() >= $this->getMin() && $this->getResult() <= $this->getMax()) ? true : false;
    }

}
