<?php
/**
 * @Entity
 * @Table(name="report")
 */
class Report
{
    /**
     * @Id
     * @Column(type="integer")
     * @GeneratedValue
     */
    private $id;

    /** @Column(type="string") */
    private $title;

    /** @Column(type="string") */
    private $description;

    /** @Column(type="datetime") */
    private $created;

    /** @Column(type="datetime") */
    private $finished;

    /**
     * @OneToOne(targetEntity="Account")
     * @JoinColumn(name="account", referencedColumnName="id")
     */
    private $account;

    /** @Column(type="boolean") */
    private $locked;

    /** @Column(type="string") */
    private $serial;

    /** @Column(type="boolean") */
    private $result;

    /** @Column(type="string") */
    private $template;

    /** @Column(type="string") */
    private $params;

    /**
     * @OneToMany(targetEntity="Test", mappedBy="report")
     */
    private $tests;
    /**
     * Constructor
     */
    public function __construct()
    {
        $this->tests = new \Doctrine\Common\Collections\ArrayCollection();
    }

    /**
     * Set id
     *
     * @param integer $id
     *
     * @return Report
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
     * @return Report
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
     * @return Report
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
     * Set created
     *
     * @param \DateTime $created
     *
     * @return Report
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
     * @return Report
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
     * Set locked
     *
     * @param boolean $locked
     *
     * @return Report
     */
    public function setLocked($locked)
    {
        $this->locked = $locked;

        return $this;
    }

    /**
     * Get locked
     *
     * @return boolean
     */
    public function getLocked()
    {
        return $this->locked;
    }

    /**
     * Set serial
     *
     * @param string $serial
     *
     * @return Report
     */
    public function setSerial($serial)
    {
        $this->serial = $serial;

        return $this;
    }

    /**
     * Get serial
     *
     * @return string
     */
    public function getSerial()
    {
        return $this->serial;
    }

    /**
     * Set result
     *
     * @param boolean $result
     *
     * @return Report
     */
    public function setResult($result)
    {
        $this->result = $result;

        return $this;
    }

    /**
     * Get result
     *
     * @return boolean
     */
    public function getResult()
    {
        return $this->result;
    }

    /**
     * Set template
     *
     * @param string $template
     *
     * @return Report
     */
    public function setTemplate($template)
    {
        $this->template = $template;

        return $this;
    }

    /**
     * Get template
     *
     * @return string
     */
    public function getTemplate()
    {
        return $this->template;
    }

    /**
     * Set params
     *
     * @param string $params
     *
     * @return Report
     */
    public function setParams($params)
    {
        $this->params = $params;

        return $this;
    }

    public function getParam($id)
    {
        $params = $this->getParams();
        $rows = explode(';', $params);
        foreach($rows as $row) {
            $item = explode('=', $row);

            if($item[0] == $id) return $item[1];
        }
        return NULL;
    }

    /**
     * Get params
     *
     * @return string
     */
    public function getParams()
    {
        return $this->params;
    }

    /**
     * Set account
     *
     * @param \Account $account
     *
     * @return Report
     */
    public function setAccount(\Account $account = null)
    {
        $this->account = $account;

        return $this;
    }

    /**
     * Get account
     *
     * @return \Account
     */
    public function getAccount()
    {
        return $this->account;
    }

    /**
     * Add test
     *
     * @param \Test $test
     *
     * @return Report
     */
    public function addTest(\Test $test)
    {
        $this->tests[] = $test;

        return $this;
    }

    /**
     * Remove test
     *
     * @param \Test $test
     */
    public function removeTest(\Test $test)
    {
        $this->tests->removeElement($test);
    }

    /**
     * Get tests
     *
     * @return \Doctrine\Common\Collections\Collection
     */
    public function getTests()
    {
        return $this->tests;
    }

    public function getUid()
    {
        if(!$this->getFinished()) return "0000000000000";

        $YYYYMMDD = $this->getFinished()->format('Ymd');
        $NNNN     = str_pad($this->getId(), 5, 0, STR_PAD_LEFT);

        return $YYYYMMDD . $NNNN;
    }
}
